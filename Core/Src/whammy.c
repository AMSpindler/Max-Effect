#include "whammy.h"
#include "main.h"                  /* HAL, hadc1 */
#include <math.h>
#include <stddef.h>

extern ADC_HandleTypeDef hadc1;

/* DMA target.  Must be reachable by DMA1 (AXI SRAM, like your audio buffers). */
static uint16_t adc_buf[WHAMMY_DMA_LEN] __attribute__((aligned(32)));
_Static_assert((WHAMMY_DMA_LEN * sizeof(uint16_t)) % 32 == 0, "WHAMMY_DMA_LEN must be a multiple of 16 (D-cache line size)");

/* ---------------------------------------------------------------------------
 * What the bar controls for each effect.  Edit to taste.
 *   param : index into that effect's settings[]
 *   min/max: parameter value at the two ends of the bar's travel
 *   log    : 1 = exponential mapping (min must be > 0)
 * ------------------------------------------------------------------------- */
typedef struct {
    effect  type;
    uint8_t param;
    float   min, max;
    bool    log;
} whammy_map_t;

static const whammy_map_t whammy_map[] = {
    { E_WAH,        0,   0.0f, 100.0f, false },   /* pedal position            */
    { E_DISTORTION, 0,   0.0f,  60.0f, false },   /* boost, dB                 */
    { E_REVERB,     1,   0.10f, 0.50f, false },   /* damping: bright <-> dark tail
                                                     (same range as the Damp menu) */
    { E_DELAY,      5,   0.0f,  1.0f,  false },   /* WowFlut/tremeloe          */
    { E_PITCH,      0,  -0.25f,  0.25f, false },  /* octave shift, continuous:
                                                     +-3 semitones (1.5 whole tones) */
};
#define WHAMMY_MAP_N  (sizeof whammy_map / sizeof whammy_map[0])

/* ---------------------------------------------------------------------------
 * State
 * ------------------------------------------------------------------------- */
static volatile effect w_target = E_BYPASS;
static volatile bool w_rearm = true;
static volatile uint16_t w_lo = WHAMMY_RAW_MIN, w_hi = WHAMMY_RAW_MAX;
static volatile uint16_t w_raw;
static float w_pos;                 /* filtered, 0..1                          */
static float w_applied;             /* position last written to the parameter  */
static bool  w_primed;              /* filter initialised                      */
static effect w_last_target = (effect)-1;
static bool  w_armed;               /* bar has caught the parameter            */
static int   w_side;                /* which side of the parameter the bar was on, -1/+1 */

#define WHAMMY_REST_HALF 3000.0f       /* half of the old 26000..32000 window */
static uint16_t w_rest = 29000u;       /* rest reading, measured in whammy_start() */

bool whammy_start(void)
{
    if (HAL_ADCEx_Calibration_Start(&hadc1, ADC_CALIB_OFFSET_LINEARITY, ADC_SINGLE_ENDED) != HAL_OK)
        return false;
    if (HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_buf, WHAMMY_DMA_LEN) != HAL_OK)
        return false;

    /* Measure the bar at rest: this becomes the centre of the rest window */
    HAL_Delay(20);
    uint32_t total = 0;
    for (unsigned k = 0; k < 16; k++) {
#if defined(__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)
        SCB_InvalidateDCache_by_Addr((uint32_t *)adc_buf, (int32_t)sizeof adc_buf);
#endif
        uint32_t sum = 0;
        for (unsigned i = 0; i < WHAMMY_DMA_LEN; i++)
            sum += *(volatile uint16_t *)&adc_buf[i];
        total += sum / WHAMMY_DMA_LEN;
        HAL_Delay(1);
    }
    w_rest = (uint16_t)(total / 16);
    return true;
}

void whammy_set_target(effect e)
{
    uint32_t pm = __get_PRIMASK();
    __disable_irq();
    w_target = e;
    w_rearm = true;  // A new preset may use the same effect with different settings.
    __set_PRIMASK(pm);
}
effect whammy_get_target(void)   { return w_target; }

void whammy_set_range(uint16_t at_rest, uint16_t at_full)
{
    w_lo = at_rest;
    w_hi = at_full;
}

uint16_t whammy_raw(void)      { return w_raw; }
float    whammy_position(void) { return w_pos; }

static const whammy_map_t *find_map(effect e)
{
    for (unsigned i = 0; i < WHAMMY_MAP_N; i++)
        if (whammy_map[i].type == e) return &whammy_map[i];
    return NULL;
}

static float to_param(const whammy_map_t *m, float x)
{
    if (m->log && m->min > 0.0f && m->max > 0.0f)
        return m->min * powf(m->max / m->min, x);
    return m->min + x * (m->max - m->min);
}

/* parameter value -> position 0..1 (inverse of to_param) */
static float to_pos(const whammy_map_t *m, float v)
{
    float x;
    if (m->log && m->min > 0.0f && m->max > 0.0f && v > 0.0f)
        x = logf(v / m->min) / logf(m->max / m->min);
    else
        x = (v - m->min) / (m->max - m->min);
    return x < 0.0f ? 0.0f : (x > 1.0f ? 1.0f : x);
}

void whammy_update(effect_pair *chain, uint8_t chain_length)
{
    /* 1. average the DMA buffer (invalidate first: with the D-cache on, the CPU
     *    would otherwise keep reading stale cached values) */
#if defined(__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)
    SCB_InvalidateDCache_by_Addr((uint32_t *)adc_buf, (int32_t)sizeof adc_buf);
#endif
    uint32_t sum = 0;
    for (unsigned i = 0; i < WHAMMY_DMA_LEN; i++)
        sum += *(volatile uint16_t *)&adc_buf[i];
    uint16_t raw = (uint16_t)(sum / WHAMMY_DMA_LEN);
    w_raw = raw;

    /* 2. normalise, filter */
    float lo = (float)w_lo, hi = (float)w_hi;
    float span = hi - lo;
    if (span < 1.0f) return;                       /* not calibrated */
    float center_lo = (float)w_rest - WHAMMY_REST_HALF;
    float center_hi = (float)w_rest + WHAMMY_REST_HALF;

    if (lo >= center_lo || hi <= center_hi)
        return;

    float x;

    if (raw < center_lo)
    {
        x = 0.5f * ((float)raw - lo) / (center_lo - lo);
    }
    else if (raw > center_hi)
    {
        x = 0.5f + 0.5f *
            ((float)raw - center_hi) / (hi - center_hi);
    }
    else
    {
        x = 0.5f;
    }
    x = x < 0.0f ? 0.0f : (x > 1.0f ? 1.0f : x);
#if WHAMMY_INVERT
    x = 1.0f - x;
#endif
    if (!w_primed) { w_pos = x; w_applied = x; w_primed = true; }
    else           w_pos += (x - w_pos) * WHAMMY_FILTER;

    if (x == 0.5f && fabsf(w_pos - 0.5f) < 0.005f)
    {
        w_pos = 0.5f;
    }

    /* 3. find the target effect and its settings in the chain */
    effect tgt = w_target;
    const whammy_map_t *m = find_map(tgt);
    float *settings = NULL;
    if (m) {
        for (uint8_t i = 0; i < chain_length; i++) {
            if (chain[i].effect_type == tgt && chain[i].effect_params.enable &&
                chain[i].effect_params.settings != NULL) {
                settings = chain[i].effect_params.settings;
                break;
            }
        }
    }

    if (w_rearm || tgt != w_last_target) {
        w_rearm = false;
        w_last_target = tgt;
        w_armed = !WHAMMY_CATCH;
        w_side = 0;
        // Force the initial write when pickup is disabled.
        w_applied = w_pos - 2.0f * WHAMMY_DEADBAND;
    }
    if (!settings) {
        w_rearm = true;
        w_side = 0;
        return;
    }

    float *dst = &settings[m->param];

    /* 4. catch-up: don't take over until the bar passes the current value */
    if (!w_armed) {
        float d = w_pos - to_pos(m, *dst);
        int side = d < 0.0f ? -1 : 1;
        if (fabsf(d) <= WHAMMY_CATCH_TOL || (w_side != 0 && side != w_side))
            w_armed = true;
        w_side = side;
        if (!w_armed) return;
        w_applied = w_pos - 2.0f * WHAMMY_DEADBAND; /* force a write now */
    }

    /* 5. only write when the bar actually moved */
    if (fabsf(w_pos - w_applied) < WHAMMY_DEADBAND &&
        !(w_pos == 0.5f && w_applied != 0.5f))
    {
        return;
    }

    w_applied = w_pos;
    *dst = to_param(m, w_pos);                     /* one float store: atomic */
}
