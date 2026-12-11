/*
 * battery.c
 *
 *  Created on: Dec 9, 2026
 *      Author: aidansp
 */
#include "battery.h"
#include "main.h"                  /* HAL, Battery_Sense pin */

extern ADC_HandleTypeDef hadc1;

volatile uint16_t battery_raw;
volatile float    battery_volts;

#define BATTERY_SAMPLES      4       /* conversions averaged per update        */
#define BATTERY_FILTER       0.12f   /* one-pole per update (250 ms -> ~2 s)   */
#define BATTERY_HYST_PCT     3       /* bar count must clear a boundary by this */

/* 1S Li-ion resting voltage -> state of charge (piecewise linear). */
static const struct { float v; uint8_t pct; } soc_table[] = {
    { 3.30f,   0 },
    { 3.50f,   5 },
    { 3.60f,  12 },
    { 3.70f,  28 },
    { 3.80f,  45 },
    { 3.90f,  62 },
    { 4.00f,  78 },
    { 4.10f,  90 },
    { 4.20f, 100 },
};
#define SOC_N (sizeof soc_table / sizeof soc_table[0])

static bool    configured;
static bool    primed;
static float   volts_f;
static uint8_t percent;
static uint8_t bars = BATTERY_NUM_BARS;

void battery_init(void)
{
    ADC_InjectionConfTypeDef cfg = {0};

    cfg.InjectedChannel                = ADC_CHANNEL_4;
    cfg.InjectedRank                   = ADC_INJECTED_RANK_1;
    cfg.InjectedSamplingTime           = ADC_SAMPLETIME_387CYCLES_5; /* divider is high impedance */
    cfg.InjectedSingleDiff             = ADC_SINGLE_ENDED;
    cfg.InjectedOffsetNumber           = ADC_OFFSET_NONE;
    cfg.InjectedOffset                 = 0;
    cfg.InjectedOffsetSignedSaturation = DISABLE;
    cfg.InjectedNbrOfConversion        = 1;
    cfg.InjectedDiscontinuousConvMode  = DISABLE;
    cfg.AutoInjectedConv               = DISABLE;
    cfg.QueueInjectedContext           = DISABLE;   /* required for software start */
    cfg.ExternalTrigInjecConv          = ADC_INJECTED_SOFTWARE_START;
    cfg.ExternalTrigInjecConvEdge      = ADC_EXTERNALTRIGINJECCONV_EDGE_NONE;
    cfg.InjecOversamplingMode          = DISABLE;

    configured = (HAL_ADCEx_InjectedConfigChannel(&hadc1, &cfg) == HAL_OK);
}

/* One averaged reading in battery volts, or a negative value on failure. */
static float battery_read_voltage(void)
{
    uint32_t sum = 0;

    for (int i = 0; i < BATTERY_SAMPLES; i++)
    {
        if (HAL_ADCEx_InjectedStart(&hadc1) != HAL_OK)
            return -1.0f;

        /* ~130 us per conversion at this sampling time.  Never call
         * HAL_ADCEx_InjectedStop(): it can stop the whammy's regular group. */
        if (HAL_ADCEx_InjectedPollForConversion(&hadc1, 2) != HAL_OK)
            return -1.0f;

        sum += HAL_ADCEx_InjectedGetValue(&hadc1, ADC_INJECTED_RANK_1);
    }

    uint16_t raw = (uint16_t)(sum / BATTERY_SAMPLES);
    battery_raw = raw;

    return (float)raw * (1.0f / 65535.0f)
           * BATTERY_VREF * BATTERY_DIVIDER * BATTERY_CAL;
}

static uint8_t volts_to_percent(float v)
{
    if (v <= soc_table[0].v)         return soc_table[0].pct;
    if (v >= soc_table[SOC_N - 1].v) return soc_table[SOC_N - 1].pct;

    for (unsigned i = 1; i < SOC_N; i++)
    {
        if (v < soc_table[i].v)
        {
            float t = (v - soc_table[i - 1].v) /
                      (soc_table[i].v - soc_table[i - 1].v);
            float p = soc_table[i - 1].pct +
                      t * (float)(soc_table[i].pct - soc_table[i - 1].pct);
            return (uint8_t)(p + 0.5f);
        }
    }
    return 100;
}

/* 3 bars: 67-100 -> 3 (high), 34-66 -> 2 (medium), 0-33 -> 1 (low).
 * Only move when the percentage is BATTERY_HYST_PCT past the boundary. */
static uint8_t percent_to_bars(uint8_t pct, uint8_t current)
{
    const int step = 100 / BATTERY_NUM_BARS;          /* 33 */
    int target = (pct + step - 1) / step;             /* ceil(pct / step) */
    if (target < 1) target = 1;
    if (target > BATTERY_NUM_BARS) target = BATTERY_NUM_BARS;

    if (!primed || target == current)
        return (uint8_t)target;

    if (target > current)
    {
        /* going up: must exceed the lower edge of the new bar by HYST */
        int edge = (target - 1) * step;
        return (pct >= edge + BATTERY_HYST_PCT) ? (uint8_t)target : current;
    }

    /* going down: must drop below the lower edge of the current bar by HYST */
    int edge = (current - 1) * step;
    return (pct + BATTERY_HYST_PCT <= edge) ? (uint8_t)target : current;
}

void battery_update(void)
{
    if (!configured)
        return;

    float v = battery_read_voltage();
    if (v < 0.0f)
        return;                      /* ADC busy this time; try next update */

    if (!primed)
        volts_f = v;
    else
        volts_f += (v - volts_f) * BATTERY_FILTER;

    battery_volts = volts_f;
    percent = volts_to_percent(volts_f);
    bars = percent_to_bars(percent, bars);
    primed = true;
}

float   battery_voltage(void)  { return volts_f; }
uint8_t battery_percent(void)  { return percent; }
uint8_t battery_bars(void)     { return bars; }

bool battery_present(void)
{
    return primed && volts_f >= BATTERY_ABSENT_V;
}

bool battery_critical(void)
{
    return battery_present() && percent <= BATTERY_CRITICAL_PCT;
}
