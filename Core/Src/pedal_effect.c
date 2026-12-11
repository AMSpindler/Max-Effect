/*
 * pedal_effect.c
 * Implementation of pedal effects and preset management.
 *
 * Target: STM32H7A3 (Cortex-M7), 48 kHz mono blocks of int16_t,
 *         TLV320AIC3204 codec.
 *
 * Conventions used by every effect below
 *   - signal[] is a block of n signed 16-bit samples, processed in place.
 *   - Internally everything is float, NORMALISED to +-1.0 (divide by 32768
 *     on the way in, multiply by 32767 and sat16() on the way out).
 *   - Every effect keeps its state in this file only (see effect_utl.h).
 *   - Any n is allowed (nothing assumes n == 128).
 *   - p.settings may be NULL; effects then act as bypassed.
 *   - Disabling an effect clears its memory, so re-enabling it never plays
 *     back an old tail.
 */

#include "pedal_effect.h"
#include <string.h>

/* ======================================================================
 * Shared data (one copy)
 * ==================================================================== */
enum { n_tune = TUNE_N, n = AUDIO_BLOCK_N }; // signal length/chunks

unsigned audio_sample_count;     /* see lfo_step_X() in effect_utl.h */

/*
 * Quarter-wave sine table, QUARTER_SINE_STEPS + 2 entries.
 * Same values scripts/quarter_sine.py generates for step_shift = 8.
 */
const float quarter_sin[QUARTER_SINE_STEPS + 2] = {
    +0.00000000f, +0.00613588f, +0.01227154f, +0.01840673f,
    +0.02454123f, +0.03067480f, +0.03680722f, +0.04293826f,
    +0.04906767f, +0.05519524f, +0.06132074f, +0.06744392f,
    +0.07356456f, +0.07968244f, +0.08579731f, +0.09190896f,
    +0.09801714f, +0.10412163f, +0.11022221f, +0.11631863f,
    +0.12241068f, +0.12849811f, +0.13458071f, +0.14065824f,
    +0.14673047f, +0.15279719f, +0.15885814f, +0.16491312f,
    +0.17096189f, +0.17700422f, +0.18303989f, +0.18906866f,
    +0.19509032f, +0.20110463f, +0.20711138f, +0.21311032f,
    +0.21910124f, +0.22508391f, +0.23105811f, +0.23702361f,
    +0.24298018f, +0.24892761f, +0.25486566f, +0.26079412f,
    +0.26671276f, +0.27262136f, +0.27851969f, +0.28440754f,
    +0.29028468f, +0.29615089f, +0.30200595f, +0.30784964f,
    +0.31368174f, +0.31950203f, +0.32531029f, +0.33110631f,
    +0.33688985f, +0.34266072f, +0.34841868f, +0.35416353f,
    +0.35989504f, +0.36561300f, +0.37131719f, +0.37700741f,
    +0.38268343f, +0.38834505f, +0.39399204f, +0.39962420f,
    +0.40524131f, +0.41084317f, +0.41642956f, +0.42200027f,
    +0.42755509f, +0.43309382f, +0.43861624f, +0.44412214f,
    +0.44961133f, +0.45508359f, +0.46053871f, +0.46597650f,
    +0.47139674f, +0.47679923f, +0.48218377f, +0.48755016f,
    +0.49289819f, +0.49822767f, +0.50353838f, +0.50883014f,
    +0.51410274f, +0.51935599f, +0.52458968f, +0.52980362f,
    +0.53499762f, +0.54017147f, +0.54532499f, +0.55045797f,
    +0.55557023f, +0.56066158f, +0.56573181f, +0.57078075f,
    +0.57580819f, +0.58081396f, +0.58579786f, +0.59075970f,
    +0.59569930f, +0.60061648f, +0.60551104f, +0.61038281f,
    +0.61523159f, +0.62005721f, +0.62485949f, +0.62963824f,
    +0.63439328f, +0.63912444f, +0.64383154f, +0.64851440f,
    +0.65317284f, +0.65780669f, +0.66241578f, +0.66699992f,
    +0.67155895f, +0.67609270f, +0.68060100f, +0.68508367f,
    +0.68954054f, +0.69397146f, +0.69837625f, +0.70275474f,
    +0.70710678f, +0.71143220f, +0.71573083f, +0.72000251f,
    +0.72424708f, +0.72846439f, +0.73265427f, +0.73681657f,
    +0.74095113f, +0.74505779f, +0.74913639f, +0.75318680f,
    +0.75720885f, +0.76120239f, +0.76516727f, +0.76910334f,
    +0.77301045f, +0.77688847f, +0.78073723f, +0.78455660f,
    +0.78834643f, +0.79210658f, +0.79583690f, +0.79953727f,
    +0.80320753f, +0.80684755f, +0.81045720f, +0.81403633f,
    +0.81758481f, +0.82110251f, +0.82458930f, +0.82804505f,
    +0.83146961f, +0.83486287f, +0.83822471f, +0.84155498f,
    +0.84485357f, +0.84812034f, +0.85135519f, +0.85455799f,
    +0.85772861f, +0.86086694f, +0.86397286f, +0.86704625f,
    +0.87008699f, +0.87309498f, +0.87607009f, +0.87901223f,
    +0.88192126f, +0.88479710f, +0.88763962f, +0.89044872f,
    +0.89322430f, +0.89596625f, +0.89867447f, +0.90134885f,
    +0.90398929f, +0.90659570f, +0.90916798f, +0.91170603f,
    +0.91420976f, +0.91667906f, +0.91911385f, +0.92151404f,
    +0.92387953f, +0.92621024f, +0.92850608f, +0.93076696f,
    +0.93299280f, +0.93518351f, +0.93733901f, +0.93945922f,
    +0.94154407f, +0.94359346f, +0.94560733f, +0.94758559f,
    +0.94952818f, +0.95143502f, +0.95330604f, +0.95514117f,
    +0.95694034f, +0.95870347f, +0.96043052f, +0.96212140f,
    +0.96377607f, +0.96539444f, +0.96697647f, +0.96852209f,
    +0.97003125f, +0.97150389f, +0.97293995f, +0.97433938f,
    +0.97570213f, +0.97702814f, +0.97831737f, +0.97956977f,
    +0.98078528f, +0.98196387f, +0.98310549f, +0.98421009f,
    +0.98527764f, +0.98630810f, +0.98730142f, +0.98825757f,
    +0.98917651f, +0.99005821f, +0.99090264f, +0.99170975f,
    +0.99247953f, +0.99321195f, +0.99390697f, +0.99456457f,
    +0.99518473f, +0.99576741f, +0.99631261f, +0.99682030f,
    +0.99729046f, +0.99772307f, +0.99811811f, +0.99847558f,
    +0.99879546f, +0.99907773f, +0.99932238f, +0.99952942f,
    +0.99969882f, +0.99983058f, +0.99992470f, +0.99998118f,
    +1.00000000f, +1.00000000f
};

_Static_assert(ARRAY_SIZE(quarter_sin) == QUARTER_SINE_STEPS + 2,
               "quarter_sin[] must have QUARTER_SINE_STEPS + 2 entries");

#define INV_32768  (1.0f / 32768.0f)

/* ======================================================================
 * Bypass
 * ==================================================================== */

void apply_bypass(int16_t* signal)
{
    (void)signal;
}

/* ======================================================================
 * Distortion
 *
 * settings[0] = boost, dB, 0 .. 60 (clamped to 0 .. DIST_MAX_BOOST_DB)
 * settings[1] = output level, dB, -60 .. 0
 * Clip shape: distortion_set_shape(), see dist_shape_t in pedal_effect.h.
 *
 * Signal path (all float):
 *   one-pole highpass -> noise gate -> boost -> pre-clip lowpass
 *   -> [ x DIST_OS upsample -> clipper -> anti-alias lowpass -> decimate ]
 *   -> DC blocker -> tone lowpass -> level
 *
 * The highpass sits BEFORE the gain so low-frequency rumble is not amplified
 * into the clipper.  The clipper runs at DIST_OS x 48 kHz so the harmonics it
 * makes above 24 kHz are removed by the anti-alias filter instead of folding
 * back into the audible band.  The tone lowpass after the decimator is the
 * "speaker" voicing.  All filters keep their state across blocks.
 * ==================================================================== */

typedef struct {
    float b0, b1, b2, a1, a2;
    float z1, z2;
} biquad_t;

/* RBJ lowpass for an arbitrary sample rate fs (coefficients only; the state
 * z1/z2 is left alone). */
static void biquad_lowpass_fs(biquad_t *b, float fc, float q, float fs)
{
    float w0    = 2.0f * PI_F * fc / fs;
    float c     = cosf(w0);
    float s     = sinf(w0);
    float alpha = s / (2.0f * q);
    float inv   = 1.0f / (1.0f + alpha);

    b->b0 = (1.0f - c) * 0.5f * inv;
    b->b1 = (1.0f - c) * inv;
    b->b2 = b->b0;
    b->a1 = -2.0f * c * inv;
    b->a2 = (1.0f - alpha) * inv;
}

static void biquad_lowpass(biquad_t *b, float fc, float q)
{
    biquad_lowpass_fs(b, fc, q, Fs);
}

/* transposed direct form II */
static inline float biquad_step(biquad_t *b, float x)
{
    float y = b->b0 * x + b->z1;
    b->z1   = b->b1 * x - b->a1 * y + b->z2;
    b->z2   = b->b2 * x - b->a2 * y;
    return y;
}

_Static_assert(DIST_OS == 1 || DIST_OS == 2 || DIST_OS == 4 || DIST_OS == 8,
               "DIST_OS must be 1, 2, 4 or 8");

/* 6th-order Butterworth = three biquads with these Q values. */
#define DIST_AA_SECTIONS 3
#if DIST_OS > 1
static const float dist_aa_q[DIST_AA_SECTIONS] = { 0.51763809f, 0.70710678f, 1.93185165f };
#endif

static struct {
    float hp_a, hp_x1, hp_y1;     /* one-pole highpass                       */
    float gate_env, gate_gain;    /* noise gate                              */
    bool  gate_open;
    biquad_t pre;                 /* lowpass before the clipper, at Fs       */
    biquad_t up[DIST_AA_SECTIONS];    /* interpolation lowpass at DIST_OS*Fs */
    biquad_t down[DIST_AA_SECTIONS];  /* anti-alias lowpass at DIST_OS*Fs    */
    float dc_x1, dc_y1;           /* DC blocker                              */
    biquad_t lpf;                 /* tone lowpass at Fs                      */
    float boost_db, gain, gain_s; /* dB -> linear, and its smoothed value    */
    float level_db, level, level_s;
    float bias_dc, tube_norm;     /* "tube" shape constants                  */
} dist;

static volatile int dist_shape_sel = DIST_SHAPE_TANH;
static bool dist_active;

void distortion_set_shape(dist_shape_t shape)
{
    if ((int)shape >= 0 && (int)shape < (int)DIST_SHAPE_COUNT)
        dist_shape_sel = (int)shape;
}

static void dist_init(void)
{
    memset(&dist, 0, sizeof dist);
    dist.hp_a = expf(-2.0f * PI_F * DIST_HPF_HZ / Fs);
    biquad_lowpass(&dist.lpf, DIST_LPF_HZ, DIST_LPF_Q);
#if DIST_PRE_LPF_ENABLE
    biquad_lowpass(&dist.pre, DIST_PRE_LPF_HZ, DIST_PRE_LPF_Q);
#endif
#if DIST_OS > 1
    for (int s = 0; s < DIST_AA_SECTIONS; ++s) {
        biquad_lowpass_fs(&dist.up[s],   DIST_AA_HZ, dist_aa_q[s], Fs * (float)DIST_OS);
        biquad_lowpass_fs(&dist.down[s], DIST_AA_HZ, dist_aa_q[s], Fs * (float)DIST_OS);
    }
#endif
    dist.bias_dc   = tanhf(DIST_TUBE_BIAS);
    dist.tube_norm = 1.0f / (1.0f + dist.bias_dc);
    dist.boost_db = 1000.0f;      /* impossible value: forces first compute */
    dist.level_db = 1000.0f;
    dist.gain   = dist.gain_s  = 1.0f;
    dist.level  = dist.level_s = 1.0f;
    dist_active = false;
}

/* The waveshaper.  x is the boosted signal (can be hundreds of times full
 * scale); the result is within about +-1. */
static inline float dist_clip(float x, int shape)
{
    switch (shape) {
    case DIST_SHAPE_ALGEBRAIC:
        return x / sqrtf(1.0f + x * x);
    case DIST_SHAPE_HARD:
        return clampf(x, -1.0f, 1.0f);
    case DIST_SHAPE_TUBE:
        return (fast_tanhf(x + DIST_TUBE_BIAS) - dist.bias_dc) * dist.tube_norm;
    case DIST_SHAPE_TANH:
    default:
        return fast_tanhf(x);
    }
}

#if DIST_GATE_ENABLE
static inline float dist_gate(float x)
{
    float a = fabsf(x);
    dist.gate_env = (a > dist.gate_env) ? a
                  : dist.gate_env + (a - dist.gate_env) * DIST_GATE_ENV_REL;

    /* Hysteresis: open above OPEN, close only below CLOSE. */
    if (dist.gate_open) {
        if (dist.gate_env < DIST_GATE_CLOSE) dist.gate_open = false;
    } else {
        if (dist.gate_env > DIST_GATE_OPEN)  dist.gate_open = true;
    }

    float target = dist.gate_open ? 1.0f : 0.0f;
    dist.gate_gain += (target - dist.gate_gain) *
                      (dist.gate_open ? DIST_GATE_ATT : DIST_GATE_REL);
    return x * dist.gate_gain;
}
#endif

void apply_distortion(int16_t* signal, params p)
{
    if (!p.enable || p.settings == NULL) {
        if (dist_active)
            dist_init();          /* clears all filter state, so no stale tail */
        return;
    }
    const bool first = !dist_active;
    dist_active = true;

    if (p.settings[0] != dist.boost_db) {
        dist.boost_db = p.settings[0];
        dist.gain = db_to_level(clampf(dist.boost_db, 0.0f, DIST_MAX_BOOST_DB));
    }
    if (p.settings[1] != dist.level_db) {
        dist.level_db = p.settings[1];
        dist.level = db_to_level(clampf(dist.level_db, -60.0f, 0.0f));
    }

    if (first) {                  /* no glide on the very first block */
        dist.gain_s  = dist.gain;
        dist.level_s = dist.level;
    }

    const int shape = dist_shape_sel;

    for (int i = 0; i < n; ++i) {
        /* Glide boost and level so changing a knob does not click. */
        dist.gain_s  += (dist.gain  - dist.gain_s)  * DIST_PARAM_SMOOTH;
        dist.level_s += (dist.level - dist.level_s) * DIST_PARAM_SMOOTH;

        float x = signal[i] * INV_32768;

        /* y[n] = a * (y[n-1] + x[n] - x[n-1]) */ // one-pole highpass
        float y = dist.hp_a * (dist.hp_y1 + x - dist.hp_x1);
        dist.hp_x1 = x;
        dist.hp_y1 = y;

#if DIST_GATE_ENABLE
        y = dist_gate(y);
#endif
        y *= dist.gain_s;
#if DIST_PRE_LPF_ENABLE
        y = biquad_step(&dist.pre, y);        /* tame highs before clipping */
#endif

#if DIST_OS > 1
        /* Zero-stuff to DIST_OS x Fs, interpolate, clip, anti-alias, and keep
         * one sample out of every DIST_OS.  The filters must run on every
         * sample of the fast rate, including the ones we throw away. */
        float acc = 0.0f;
        for (int k = 0; k < DIST_OS; ++k) {
            float u = (k == 0) ? y * (float)DIST_OS : 0.0f;
            for (int s = 0; s < DIST_AA_SECTIONS; ++s)
                u = biquad_step(&dist.up[s], u);
            u = dist_clip(u, shape);
            for (int s = 0; s < DIST_AA_SECTIONS; ++s)
                u = biquad_step(&dist.down[s], u);
            acc = u;
        }
        y = acc;
#else
        y = dist_clip(y, shape);
#endif

        /* DC blocker: the "tube" shape (and any asymmetric clipping) adds DC. */
        float d = y - dist.dc_x1 + DIST_DC_R * dist.dc_y1;
        dist.dc_x1 = y;
        dist.dc_y1 = d;

        y = biquad_step(&dist.lpf, d);               // tone lowpass

        signal[i] = sat16(y * dist.level_s * 32767.0f);
    }
}

/* ======================================================================
 * Reverb (Freeverb-style: 8 modulated combs -> 4 allpasses)
 *
 * settings[0] = feedback / room size, 0.7 .. 0.98 (clamped to REVERB_MAX_G)
 * settings[1] = damping, 0.1 .. 0.5
 * settings[2] = mix, 0 .. 1 (0 = all dry, 1 = all wet; equal-power crossfade)
 * settings[3] = gain, dB, 0 .. 60 (output level)
 * ==================================================================== */

/* Canonical Freeverb 44.1 kHz delays scaled to 48 kHz. */
static const unsigned reverb_comb_L[8] = { 1215, 1293, 1390, 1476, 1548, 1623, 1695, 1760 };
static const unsigned reverb_ap_L[4]   = {  605,  480,  371,  245 };

static const float reverb_lfo_rates[4]  = { 0.21f, 0.31f, 0.46f, 0.67f };
static const float reverb_lfo_phases[4] = { 0.0f,  0.25f, 0.5f,  0.75f };

struct reverb_comb {
    float    buf[REVERB_COMB_SIZE];
    float    filterstore;      /* one-pole LP state (the "damp" filter) */
    unsigned idx;              /* write head; read is (idx - delay) & mask */
    unsigned delay;
};

struct reverb_allpass {
    float    buf[REVERB_AP_SIZE];
    unsigned idx;
    unsigned delay;
};

static struct {
    struct reverb_comb    combs[8];
    struct reverb_allpass allpasses[4];
    struct lfo_slow       lfo[4];
    float damp;                /* LP pole */
    float g;                   /* feedback gain shared by all combs */
} reverb_state;

static bool reverb_active;

static void reverb_clear(void)
{
    for (int k = 0; k < 8; k++) {
        memset(reverb_state.combs[k].buf, 0, sizeof reverb_state.combs[k].buf);
        reverb_state.combs[k].filterstore = 0.0f;
    }
    for (int k = 0; k < 4; k++)
        memset(reverb_state.allpasses[k].buf, 0, sizeof reverb_state.allpasses[k].buf);
}

static void reverb_init(void)
{
    memset(&reverb_state, 0, sizeof reverb_state);
    reverb_state.g    = 0.84f;
    reverb_state.damp = 0.25f;

    for (int k = 0; k < 8; k++)
        reverb_state.combs[k].delay = reverb_comb_L[k];
    for (int k = 0; k < 4; k++)
        reverb_state.allpasses[k].delay = reverb_ap_L[k];
    for (int k = 0; k < 4; k++) {
        set_lfo_freq_X(&reverb_state.lfo[k], reverb_lfo_rates[k]);
        reverb_state.lfo[k].lfo.idx = fraction_to_u32(reverb_lfo_phases[k]);
    }
    reverb_active = false;
}

void apply_reverb(int16_t* signal, params p)
{
    if (!p.enable || p.settings == NULL) {
        if (reverb_active) {
            reverb_clear();
            reverb_active = false;
        }
        return;
    }
    reverb_active = true;

    reverb_state.g    = clampf(p.settings[0], 0.0f, REVERB_MAX_G);
    reverb_state.damp = clampf(p.settings[1], 0.0f, 0.95f);

    const float damp = reverb_state.damp;
    const float g    = reverb_state.g;

    struct sincos mix = fastsincos(clampf(p.settings[2], 0.0f, 1.0f) * 0.25f);
    const float level = db_to_level(clampf(p.settings[3], 0.0f, 60.0f));
    const float dry_g = mix.cos * level;
    const float wet_g = mix.sin * REVERB_SCALEWET * level;

    for (int i = 0; i < n; ++i) {
        float in    = signal[i] * INV_32768;
        float input = in * REVERB_FIXEDGAIN;
        float wet   = 0.0f;

        /* All four advance every sample, whichever combs read them. */
        float lfo[4];
        for (int k = 0; k < 4; k++)
            lfo[k] = lfo_step_X(&reverb_state.lfo[k], lfo_sinewave);

        for (int k = 0; k < 8; k++) {
            struct reverb_comb *c = &reverb_state.combs[k];

            /* Interpolated read: truncating would make the read pointer
             * jump a whole sample as the LFO sweeps (broadband clicks). */
            float d     = (float)c->delay + lfo[k & 3] * REVERB_MOD_DEPTH;
            unsigned id = (unsigned)d;
            float lo    = c->buf[(c->idx - id)     & REVERB_COMB_MASK];
            float hi    = c->buf[(c->idx - id - 1) & REVERB_COMB_MASK];
            float out   = linear(d - (float)id, lo, hi);

            c->filterstore = out + damp * (c->filterstore - out);
            c->buf[c->idx++ & REVERB_COMB_MASK] = input + g * c->filterstore;
            wet += out;
        }

        /* Schroeder allpass: output = buf - input; feedback = input + 0.5*buf. */
        for (int k = 0; k < 4; k++) {
            struct reverb_allpass *a = &reverb_state.allpasses[k];
            float buf = a->buf[(a->idx - a->delay) & REVERB_AP_MASK];
            a->buf[a->idx++ & REVERB_AP_MASK] = wet + 0.5f * buf;
            wet = buf - wet;
        }

        float out = in * dry_g + wet * wet_g;
        signal[i] = sat16(out * 32767.0f);

        audio_sample_count++;      /* exactly once per sample */
    }
}

/* ======================================================================
 * Delay / echo (tape-echo model)
 *
 * settings[0] = blend       0 .. 1
 * settings[1] = sustain     0 .. 1.1   (feedback)
 * settings[2] = time        ms, 50 .. 672
 * settings[3] = record      0 .. 2     (record level)
 * settings[4] = tone        Hz, ~1700 .. 17400
 * settings[5] = wow/flutter 0 .. 1
 * ==================================================================== */

/* One-pole lowpass.  a = exp(-2*pi*fc/fs) = pow2(-2*pi*fc/fs / ln 2);
 * 9.06472 = 2*pi/ln(2). */
struct echo_onepole {
    float a, z;
};

static inline void echo_onepole_set_cutoff(struct echo_onepole *lpf, float fc_hz)
{
    lpf->a = pow2(-9.06472028f * fc_hz / Fs);
}

static inline float echo_onepole_step(struct echo_onepole *lpf, float x)
{
    /* y[n] = (1-a)*x[n] + a*y[n-1], folded into one fma */
    lpf->z = x + lpf->a * (lpf->z - x);
    return lpf->z;
}

struct echo_model {
    float preamp_drive;
    float preamp_asymmetry;
    float record_fc;
    float playback_fc;
    float feedback_fc;
    float wow_scale;
    float wow_rate;
    float flutter_scale;
    float flutter_rate;
    float max_feedback;
    float delay_smooth;      /* PER-SAMPLE smoothing of the delay time */
};

/* Echoplex EP-1/2/3 style parameters; this is a blend tuned by ear. */
static const struct echo_model model = {
    /*preamp_drive=*/     1.27f,
    /*preamp_asymmetry=*/ 0.15f,
    /*record_fc=*/        6500.0f,
    /*playback_fc=*/      5500.0f,
    /*feedback_fc=*/      4500.0f,
    /*wow_scale=*/        0.85f,
    /*wow_rate=*/         1.5f,
    /*flutter_scale=*/    0.90f,
    /*flutter_rate=*/     9.0f,
    /*max_feedback=*/     1.05f,
    /*delay_smooth=*/     0.00012f
};

static struct {
    float target_blend, blend;
    float target_sustain, sustain;
    float target_delay_s, delay_s;
    float target_record_level, record_level;
    float target_tone, tone, last_tone;
    float target_wow, wow;

    int sos_mode;

    uint32_t wow_phase;
    uint32_t wow_mod_phase;
    uint32_t flutter_phase;

    float preamp_dc_offset;   /* tanh(preamp_asymmetry): DC the waveshaper adds */
    float last_blend, dry_gain, wet_gain;

    struct echo_onepole record_lpf;
    struct echo_onepole playback_lpf;
    struct echo_onepole feedback_lpf;

    unsigned idx;
    int16_t array[ECHO_ARRAY_LEN];
} echo;

static bool echo_active;

static void echo_clear(void)
{
    memset(echo.array, 0, sizeof echo.array);
    echo.idx = 0;
    echo.record_lpf.z = echo.playback_lpf.z = echo.feedback_lpf.z = 0.0f;
}

static void echo_init(void)
{
    memset(&echo, 0, sizeof echo);

    echo.target_blend        = 0.2f;
    echo.target_sustain      = 0.3f;
    echo.target_delay_s      = 0.375f;
    echo.target_record_level = 0.5f;
    echo.target_tone         = 6400.0f;
    echo.target_wow          = 0.2f;
    echo.sos_mode            = 0;

    /* Start the smoothed values AT the targets.  Starting at zero would put
     * the delay at 1 sample and the tone filter at ~5 Hz until they glide up. */
    echo.blend        = echo.target_blend;
    echo.sustain      = echo.target_sustain;
    echo.delay_s      = echo.target_delay_s;
    echo.record_level = echo.target_record_level;
    echo.tone         = echo.target_tone;
    echo.last_tone    = echo.tone;
    echo.wow          = echo.target_wow;

    echo.preamp_dc_offset = tanhf(model.preamp_asymmetry);
    echo.last_blend = -1.0f;                 /* force first gain computation */

    echo_onepole_set_cutoff(&echo.record_lpf,   model.record_fc);
    echo_onepole_set_cutoff(&echo.feedback_lpf, model.feedback_fc);
    echo_onepole_set_cutoff(&echo.playback_lpf, echo.tone);
    echo_active = false;
}

void apply_delay(int16_t* signal, params p)
{
    if (!p.enable || p.settings == NULL) {
        if (echo_active) {
            echo_clear();
            echo_active = false;
        }
        return;
    }
    echo_active = true;

    echo.target_blend        = clampf(p.settings[0], 0.0f, 1.0f);
    echo.target_sustain      = clampf(p.settings[1], 0.0f, 1.1f);
    echo.target_delay_s      = clampf(p.settings[2] * 0.001f, ECHO_DELAY_MIN_S, ECHO_DELAY_MAX_S);
    echo.target_record_level = clampf(p.settings[3], 0.0f, 2.0f);
    echo.target_tone         = clampf(p.settings[4], 200.0f, 18000.0f);
    echo.target_wow          = clampf(p.settings[5], 0.0f, 1.0f);

    for (int i = 0; i < n; ++i) {
        /* Per-sample smoothing of the pots (avoids zipper noise).  Doing this
         * once per block instead would make the delay-time glide take ~20 s. */
        echo.blend        = linear(ECHO_SMOOTH, echo.blend,        echo.target_blend);
        echo.sustain      = linear(ECHO_SMOOTH, echo.sustain,      echo.target_sustain);
        echo.record_level = linear(ECHO_SMOOTH, echo.record_level, echo.target_record_level);
        echo.tone         = linear(ECHO_SMOOTH, echo.tone,         echo.target_tone);
        echo.wow          = linear(ECHO_SMOOTH, echo.wow,          echo.target_wow);
        echo.delay_s      = linear(model.delay_smooth, echo.delay_s, echo.target_delay_s);

        /* Normalise the input; the delay line and filters work in +-1. */
        float x = signal[i] * INV_32768;

        /* 1. Preamp waveshaper - always in the path, so the colouration is
         *    present even with BLEND fully dry. */
        float preamp_out;
        if (model.preamp_asymmetry > 0.05f) {
            /* tube: asymmetric -> even harmonics */
            preamp_out = fast_tanhf(x * model.preamp_drive + model.preamp_asymmetry)
                         - echo.preamp_dc_offset;
        } else {
            /* solid state: symmetric */
            preamp_out = fast_tanhf(x * model.preamp_drive);
        }

        /* 2. Wow and flutter.  A slow second oscillator drifts the wow rate
         *    so it wanders instead of repeating exactly. */
        echo.wow_mod_phase += fraction_to_u32(ECHO_WOW_MOD_FREQ / Fs);
        float wow_mod = fastsincos(u32_to_fraction(echo.wow_mod_phase)).sin;

        float wow_rate_hz = model.wow_rate * (1.0f + 0.25f * wow_mod);
        echo.wow_phase += fraction_to_u32(wow_rate_hz / Fs);

        float wow_depth_s  = echo.delay_s * 0.005f * model.wow_scale * echo.wow;
        float wow_offset_s = fastsincos(u32_to_fraction(echo.wow_phase)).sin * wow_depth_s;

        echo.flutter_phase += fraction_to_u32(model.flutter_rate / Fs);
        float flutter_depth_s  = echo.delay_s * 0.0005f * model.flutter_scale * echo.wow;
        float flutter_offset_s = fastsincos(u32_to_fraction(echo.flutter_phase)).sin * flutter_depth_s;

        float read_pos = (echo.delay_s + wow_offset_s + flutter_offset_s) * Fs;
        if (read_pos < 1.0f)                            read_pos = 1.0f;
        if (read_pos > (float)(ECHO_ARRAY_LEN - 2))     read_pos = (float)(ECHO_ARRAY_LEN - 2);

        /* 3. Read BEFORE write so we get the old loop content. */
        float tape_out = sample_array_read_s16(read_pos, &echo.idx, echo.array);

        /* 4. Playback LPF follows the tone pot.  Only recompute the pole
         *    (a powf) when the cutoff has moved by more than 1 Hz. */
        if (fabsf(echo.tone - echo.last_tone) > 1.0f) {
            echo.last_tone = echo.tone;
            echo_onepole_set_cutoff(&echo.playback_lpf, clampf(echo.tone, 200.0f, 18000.0f));
        }
        float wet = echo_onepole_step(&echo.playback_lpf, tape_out);

        /* 5. Feedback path: each trip around the loop loses a bit more top
         *    end - that is the tape-echo sound. */
        float fb = echo_onepole_step(&echo.feedback_lpf, wet);

        /* 6. Write: new signal + feedback, soft-clipped to keep the loop bounded. */
        float record_signal = echo_onepole_step(&echo.record_lpf, preamp_out * echo.record_level);
        float feedback_amt  = echo.sos_mode ? 1.0f : echo.sustain * model.max_feedback;
        sample_array_write_s16(fast_tanhf(record_signal + fb * feedback_amt),
                               &echo.idx, echo.array);

        /* 7. Equal-power blend (blend 0..1 -> 0..90 degrees). */
        if (fabsf(echo.blend - echo.last_blend) > 0.001f) {
            echo.last_blend = echo.blend;
            struct sincos gains = fastsincos(echo.blend * 0.25f);
            echo.dry_gain = gains.cos;
            echo.wet_gain = gains.sin;
        }

        float out = preamp_out * echo.dry_gain + wet * echo.wet_gain;
        signal[i] = sat16(out * 32767.0f);
    }
}

/* ======================================================================
 * Pitch shift (two crossfaded, sweeping read heads)
 *
 * settings[0] = octave shift, -1 .. 1   (PITCH_MAX_OCT; continuous: it can be moved while
 *               playing, e.g. by the whammy bar)
 * settings[1] = feedback / decay, 0 .. 1  (limited to 0.9)
 *
 * Each head reads the delay line at a delay d that changes by -step per
 * sample (step = 2^oct - 1: forwards raises the pitch, backwards lowers it).
 * When a head's sweep wraps, its delay restarts from the beginning of the
 * sweep; its crossfade weight is zero at that moment, so the restart is
 * inaudible.
 *
 * The delay of each head is accumulated sample by sample, so when the shift
 * changes the pitch just glides to the new value.  (Computing the delay from
 * "sweep position x step" instead makes the read position jump whenever step
 * changes, which is a click.)  The octave setting itself is smoothed
 * (PITCH_SMOOTH_MS) and the resulting step is ramped linearly across each
 * block.
 *
 * Everything below runs once PER SAMPLE: the head positions, the crossfade
 * weights and the write.
 * ==================================================================== */

static struct {
    float feedback;
    float oct_set, fb_set;       /* last settings seen (change detection)   */
    float oct_tgt;               /* target octave from settings[0]          */
    float oct_cur;               /* smoothed octave                         */
    float step_cur;              /* step at the end of the previous block   */
    float d1, d2;                /* read delays of the two heads, samples   */
    bool  primed;                /* oct_cur / d1 / d2 initialised           */
    biquad_t pre;                /* lowpass in front of the delay line      */
    unsigned phase, idx;
    float array[4 * DISCONT_STEPS];
} pitch;

static inline float pitch_step_of(float oct) { return pow2(oct) - 1.0f; }

/* Where each head's delay starts when its sweep wraps. */
static inline float pitch_d_start(float step)
{
    return (step > 0.0f) ? (float)DISCONT_STEPS * step : 1.0f;
}

static void pitch_apply(const params *p)
{
    pitch.oct_tgt  = clampf(p->settings[0], -PITCH_MAX_OCT, PITCH_MAX_OCT);
    pitch.feedback = clampf(p->settings[1], 0.0f, 0.9f);
    pitch.oct_set  = p->settings[0];
    pitch.fb_set   = p->settings[1];
}

static void pitch_init(void)
{
    memset(&pitch, 0, sizeof pitch);   /* oct 0 = no shift, feedback 0 */
    biquad_lowpass(&pitch.pre, PITCH_PRE_LPF_HZ, PITCH_PRE_LPF_Q);
}

void apply_pitch_shift(int16_t* signal, params p)
{
    if (!p.enable || p.settings == NULL) {
        if (pitch.phase != 0 || pitch.idx != 0)
            pitch_init();
        return;
    }

    if (!pitch.primed || p.settings[0] != pitch.oct_set || p.settings[1] != pitch.fb_set)
        pitch_apply(&p);

    if (!pitch.primed) {
        /* First block after enabling: start at the target, no glide from 0. */
        pitch.oct_cur  = pitch.oct_tgt;
        pitch.step_cur = pitch_step_of(pitch.oct_cur);
        /* Head 1 starts a sweep, head 2 is half a sweep in (see below). */
        const float half = (float)(DISCONT_STEPS / 2);
        pitch.d1 = pitch_d_start(pitch.step_cur);
        pitch.d2 = pitch.step_cur > 0.0f ? pitch.step_cur * ((float)DISCONT_STEPS - half)
                                         : 1.0f + half * -pitch.step_cur;
        pitch.primed = true;
    }

    /* Glide the octave setting (time constant PITCH_SMOOTH_MS), then ramp the
     * step linearly from the last block's value to this block's. */
    const float k = 1.0f - expf(-(float)n / (Fs * (PITCH_SMOOTH_MS * 0.001f)));
    pitch.oct_cur += (pitch.oct_tgt - pitch.oct_cur) * k;
    const float step_end = pitch_step_of(pitch.oct_cur);
    const float dstep    = (step_end - pitch.step_cur) / (float)n;
    float step           = pitch.step_cur;
    pitch.step_cur       = step_end;

    const uint32_t mask = DISCONT_STEPS - 1;
    const float dmax    = (float)(ARRAY_SIZE(pitch.array) - 2);

    for (int k2 = 0; k2 < n; ++k2) {
        float dry = signal[k2] * INV_32768;   /* (the dry signal is not output: pure wet) */
        /* Highs (hiss, pick noise) are the first thing to sound bad after a
         * pitch change: down-shifted they drop into the middle of the audible
         * band, up-shifted they fold back (alias).  Filter before the line. */
        float in = biquad_step(&pitch.pre, dry);

        step += dstep;

        uint32_t phase = pitch.phase++;
        uint32_t i  = phase & mask;
        uint32_t ni = (i + DISCONT_STEPS / 2) & mask;

        /* A head whose sweep wraps restarts at the start delay (its weight
         * is zero then).  Otherwise the delay moves by -step per sample. */
        if (i == 0)  pitch.d1 = pitch_d_start(step); else pitch.d1 -= step;
        if (ni == 0) pitch.d2 = pitch_d_start(step); else pitch.d2 -= step;
        pitch.d1 = clampf(pitch.d1, 0.0f, dmax);
        pitch.d2 = clampf(pitch.d2, 0.0f, dmax);

        /* Trapezoid-shaped crossfade (raised-cosine ramps).  Head 1 fades in
         * over the first R samples of its sweep, plays alone, then fades out
         * over R samples starting at the half-way point; head 2 is the same
         * shifted by half a sweep, so w1 + w2 = 1 always (this also holds at
         * zero shift, where both heads read the same sample, so there is no
         * special case and no click when the shift passes through zero).
         * Two heads at different delays comb-filter each other while both are
         * audible; keeping R short means that happens only for a short time
         * (PITCH_XFADE = 1.0 is the full overlap). */
        const float half = (float)(DISCONT_STEPS / 2);
        const float rmp  = half * PITCH_XFADE;
        float t;
        if (i < DISCONT_STEPS / 2) {
            t = (float)i / rmp;
        } else {
            t = 1.0f - (float)(i - DISCONT_STEPS / 2) / rmp;
        }
        t = clampf(t, 0.0f, 1.0f);
        float sw = fastsincos(t * 0.25f).sin;   /* sin(pi/2 * t) */
        float w1 = sw * sw;
        float w2 = 1.0f - w1;

        float out = sample_array_read(pitch.d1, &pitch.idx, pitch.array) * w1
                  + sample_array_read(pitch.d2, &pitch.idx, pitch.array) * w2;

        /* fast_tanhf keeps the feedback loop bounded */
        sample_array_write(fast_tanhf(linear(pitch.feedback, in, out)),
                           &pitch.idx, pitch.array);

        signal[k2] = sat16(out * 32767.0f);
    }
}

/* ======================================================================
 * Wah
 *
 * settings[0] = pedal position, 0 .. 100 (log sweep WAH_MIN_FREQ..WAH_MAX_FREQ)
 * settings[1] = mix, 0 .. 1 (0 = all dry, 1 = all wah; equal-power crossfade)
 * settings[2] = gain, dB, 0 .. 60 (output level, before the soft clip)
 *
 * Virtual-analog Crybaby: Chamberlin state-variable filter, 2x oversampled,
 * resonant band-pass mixed with the dry signal, then a monotonic soft clip.
 * The filter coefficient is ramped linearly across each block so there is
 * no zipper noise at block boundaries.
 *
 * WAH_ARM_DSP (disabled) is the old FIR band-pass branch.  It needs
 * filters.c and ONE FIR instance (fir_S); it must not share
 * firCoeffsBuffer/firStateBuffer with any other filter.
 * ==================================================================== */

#ifdef WAH_CRYBABY
static struct {
    float bp, lp;        /* SVF state */
    float fc, f;         /* smoothed centre frequency (Hz), its coefficient */
} wah;

/* Chamberlin coefficient for a 2x-oversampled step: F = 2*sin(pi*fc/(2*Fs)) */
static inline float wah_coeff(float fc)
{
    return 2.0f * sinf(PI_F * fc / (2.0f * Fs));
}

static void wah_init(void)
{
    wah.bp = wah.lp = 0.0f;
    wah.fc = 800.0f;
    wah.f  = wah_coeff(wah.fc);
}
#else
static void wah_init(void) {}
#endif

void apply_wah(int16_t* signal, params p)
{
#ifdef WAH_CRYBABY
    if (!p.enable || p.settings == NULL) {
        wah.bp = wah.lp = 0.0f;
        return;
    }

    float pos = clampf(p.settings[0] * 0.01f, 0.0f, 1.0f);

    /* logarithmic sweep */
    float target_fc = WAH_MIN_FREQ * powf(WAH_MAX_FREQ / WAH_MIN_FREQ, pos);

    wah.fc += (target_fc - wah.fc) * 0.25f;

    float f0 = wah.f;
    float f1 = wah_coeff(wah.fc);
    float df = (f1 - f0) / (float)n;
    float f  = f0;
    wah.f = f1;

    const float q = 1.0f / WAH_Q;        /* damping */

    struct sincos mix = fastsincos(clampf(p.settings[1], 0.0f, 1.0f) * 0.25f);
    const float level = db_to_level(clampf(p.settings[2], 0.0f, 60.0f));
    const float dry_g = mix.cos * level;
    const float wet_g = mix.sin * level;

    for (int i = 0; i < n; i++) {
        float in = signal[i] * INV_32768;
        f += df;

        float hp = in - wah.lp - q * wah.bp;
        wah.bp += f * hp;
        wah.lp += f * wah.bp;

        hp = in - wah.lp - q * wah.bp;
        wah.bp += f * hp;
        wah.lp += f * wah.bp;

        float out = dry_g * in + wet_g * wah.bp;

        /* monotonic soft clip: y = x - 4x^3/27 rises smoothly to 1.0 at
         * x = 1.5 and never folds back */
        out = clampf(out, -1.5f, 1.5f);
        out = out - out * out * out * (4.0f / 27.0f);

        signal[i] = sat16(out * 32767.0f);
    }
#endif
#ifdef WAH_ARM_DSP
    static float last_freqSet = -1.0f;
    if (p.enable && p.settings != NULL) {
        float freqset = p.settings[0];
        if (freqset != last_freqSet) {
            float freq = ((WAH_MAX_FREQ - WAH_B - WAH_MIN_FREQ) * 0.01f) * freqset + WAH_MIN_FREQ;
            update_my_FIR_filter(FILTER_BANDPASS, freq, freq + WAH_B, Fs, &fir_S);
            last_freqSet = freqset;
        }
        Process_DSP_Block(&signal[0], &signal[0], &fir_S);   /* BLOCK_SIZE samples */
    }
#endif
}

/* ======================================================================
 * Init
 * ==================================================================== */

void pedal_effects_init(void)
{
    audio_sample_count = 0;
    dist_init();
    reverb_init();
    echo_init();
    pitch_init();
    wah_init();
}

/* ======================================================================
 * Effect chain
 * ==================================================================== */

// Insert an effect into the chain at loc & return the new length of the chain
uint8_t insert_effect(effect e, params p, effect_pair* effect_chain, uint8_t loc, uint8_t chain_length)
{
    if (chain_length >= NUM_EFFECTS) return chain_length; // at max size already
    loc = (loc > chain_length) ? chain_length : loc;

    // Shift right
    for (int i = (int)chain_length - 1; i >= (int)loc; --i) {
        effect_chain[i + 1] = effect_chain[i];
    }

    effect_chain[loc].effect_type   = e;
    effect_chain[loc].effect_params = p;

    return ++chain_length;
}

uint8_t append_effect(effect e, params p, effect_pair* effect_chain, uint8_t chain_length)
{
    return insert_effect(e, p, effect_chain, chain_length, chain_length);
}

// Remove effect from location in the chain and return the new length of the chain
uint8_t remove_effect(effect_pair* effect_chain, uint8_t loc, uint8_t chain_length)
{
    if (chain_length == 0) return 0;
    loc = (loc >= chain_length) ? chain_length - 1 : loc;

    for (uint8_t i = loc; i < chain_length - 1; ++i) {
        effect_chain[i] = effect_chain[i + 1];
    }

    return --chain_length;
}

// Update effect from the chain: put e & p into chain at loc
void update_effect(effect e, params p, effect_pair* effect_chain, uint8_t loc)
{
    effect_chain[loc].effect_type   = e;
    effect_chain[loc].effect_params = p;
}

// Toggle effect on/off from the chain at loc
void toggle_effect(effect_pair* effect_chain, uint8_t loc)
{
    effect_chain[loc].effect_params.enable = !effect_chain[loc].effect_params.enable;
}

/* ======================================================================
 * Tuner
 *
 * The audio path (apply_effect_chain, runs once per DMA block in PendSV)
 * only COLLECTS samples: it copies every 2nd sample (fs = 24 kHz) into
 * tune_signal[] and raises a flag when TUNE_N samples are ready.  That is a
 * few microseconds per block.
 *
 * The expensive part (squelch check, Hann window, FFT, HPS pitch detection
 * and the UI update) is done by tuner_process(), which must be called from
 * the main loop:
 *
 *     while (1) {
 *         if (tuner_frame_ready())
 *             tuner_process(tune_signal);
 *         ...
 *     }
 *
 * While a frame is waiting to be processed the audio path stops collecting
 * (the buffer is "owned" by the main loop), so the two never touch
 * tune_signal[] at the same time and no copy is needed.
 * 2048 samples at 24 kHz = ~85 ms per frame; covers 40 Hz to 5500 Hz.
 * ==================================================================== */

static volatile bool tune_full;       /* set by audio path, cleared by tuner_process() */
static int           tune_idx;        /* only touched by the audio path */

bool tuner_frame_ready(void)
{
    return __atomic_load_n(&tune_full, __ATOMIC_ACQUIRE);
}

void tuner_process(complex_t *tune_signal)
{
    if (!tuner_frame_ready())
        return;

    /* Peak amplitude check to ignore silence / noise floor */
    double max_amp = 0.0;
    for (int i = 0; i < n_tune; i++) {
        double amp = fabs(creal(tune_signal[i]));
        if (amp > max_amp) max_amp = amp;
    }

    if (max_amp > 300.0) {            /* squelch threshold (~1% of full scale) */
        apply_window_hann(tune_signal, n_tune);
        radix2_dif_fft(tune_signal, n_tune, FFT_FORWARD);
        double pitch = detect_pitch_hps(tune_signal, n_tune, 24000.0, 3);
        if (pitch >= 40.0 && pitch <= 5500.0) {
            UI_Tuner_SetFrequency(pitch);
        }
    } else {
        UI_Tuner_SetFrequency(0.0);   /* reset / waiting... */
    }

    /* Hand the buffer back to the audio path. */
    __atomic_store_n(&tune_full, false, __ATOMIC_RELEASE);
}

// Apply a chain of effects
void apply_effect_chain(int16_t* signal, effect_pair* effect_chain, uint8_t chain_length, bool tuner,complex_t *tune_signal)
{
	if (!tuner) {
		if (!tuner_frame_ready())
			tune_idx = 0;          /* start a fresh frame next time the tuner is on */
    	for (int i = 0; i < chain_length; i++) {
			effect e = effect_chain[i].effect_type;
			params p = effect_chain[i].effect_params;
			switch (e) {
				case E_BYPASS:
					apply_bypass(signal); break;
				case E_DISTORTION:
					apply_distortion(signal, p); break;
				case E_REVERB:
					apply_reverb(signal, p); break;
				case E_DELAY:
					apply_delay(signal, p); break;
				case E_PITCH:
					apply_pitch_shift(signal, p); break;
				case E_WAH:
					apply_wah(signal, p); break;
			}
		}
    } else {
	  /* Collect only; the analysis happens in tuner_process(). */
	  if (tuner_frame_ready())
		  return;                 /* main loop still busy with the last frame */

	  for (int i = 0; i < n; i += 2) {
		  if (tune_idx < n_tune) {
			  tune_signal[tune_idx++] = (double)signal[i] + 0.0 * I;
		  }
	  }

	  if (tune_idx >= n_tune) {
		  tune_idx = 0;
		  __atomic_store_n(&tune_full, true, __ATOMIC_RELEASE);   /* frame complete */
	  }
    }
}

/* ======================================================================
 * Presets
 * ==================================================================== */

#define N_EFFECT_TYPES 6   /* E_BYPASS .. E_WAH */

/* Number of settings values each effect type uses (matches the arrays in main.c). */
static const uint8_t effect_n_settings[N_EFFECT_TYPES] = {
    1,  /* E_BYPASS     */
    2,  /* E_DISTORTION */
    4,  /* E_REVERB     */
    6,  /* E_DELAY      */
    2,  /* E_PITCH      */
    3,  /* E_WAH        */
};

/* Default values of each effect type (start-up sound and blank presets). */
#define DEFAULT_SETTINGS {                              \
    { 0.0f },                                           \
    { 30.0f, -22.0f },                                  \
    { 0.75f, 0.25f, 0.50f, 0.0f },                      \
    { 0.5f, 0.3f, 250.0f, 0.8f, 1739.25f, 0.0f },       \
    { 0.0f, 0.0f },                                     \
    { 0.5f, 0.85f, 0.0f },                              \
}

static const float default_settings[N_EFFECT_TYPES][PEDAL_MAX_SETTINGS] = DEFAULT_SETTINGS;

/* The live settings array of each effect type (starts at the defaults). */
static float live_settings[N_EFFECT_TYPES][PEDAL_MAX_SETTINGS] = DEFAULT_SETTINGS;

float *pedal_settings(effect e)
{
    return ((int)e >= 0 && (int)e < N_EFFECT_TYPES) ? live_settings[e] : NULL;
}

/* Storage for the saved presets (deep copies). */
typedef struct {
    effect_pair chain[NUM_EFFECTS];
    float       values[NUM_EFFECTS][PEDAL_MAX_SETTINGS];
} preset_slot_t;
static preset_slot_t preset_slots[NUM_PRESETS];

// Save a preset: copy the chain entries and their settings values
void save_preset(Preset* presets, uint8_t loc, effect_pair* effect_chain, uint8_t chain_length)
{
    if (loc >= NUM_PRESETS) return;
    if (chain_length > NUM_EFFECTS) chain_length = NUM_EFFECTS;

    preset_slot_t *s = &preset_slots[loc];
    memset(s, 0, sizeof *s);
    for (uint8_t i = 0; i < chain_length; i++) {
        effect e = effect_chain[i].effect_type;
        s->chain[i] = effect_chain[i];
        if ((int)e >= 0 && (int)e < N_EFFECT_TYPES && effect_chain[i].effect_params.settings != NULL)
            memcpy(s->values[i], effect_chain[i].effect_params.settings,
                   effect_n_settings[e] * sizeof(float));
        s->chain[i].effect_params.settings = s->values[i];
    }
    presets[loc].chain  = s->chain;
    presets[loc].length = chain_length;
}

// Reset a preset to blank: every effect, disabled, at its default values.
// (Uses the defaults, not the live values, which hold whatever played last.)
void preset_clear(Preset* presets, uint8_t loc)
{
    static const effect order[NUM_EFFECTS] = {
        E_DISTORTION, E_REVERB, E_DELAY, E_PITCH, E_WAH
    };

    effect_pair chain[NUM_EFFECTS];

    for (uint8_t i = 0; i < NUM_EFFECTS; i++) {
        chain[i].effect_type = order[i];
        chain[i].effect_params.enable = false;
        /* save_preset only reads the values (it copies them) */
        chain[i].effect_params.settings = (float *)default_settings[order[i]];
    }

    save_preset(presets, loc, chain, NUM_EFFECTS);
}

/* An effect that is no longer in the chain is never called again, so it never
 * gets the chance to clear its state (reverb/echo tails, filter memories).  If
 * it were added again later, that old audio would play.  Calling it once with
 * the effect disabled makes it clear itself; the signal pointer is not used then. */
static void effect_reset_if_unused(effect e, const effect_pair *chain, uint8_t len)
{
    for (uint8_t i = 0; i < len; i++)
        if (chain[i].effect_type == e) return;
    params off = { false, NULL };
    switch (e) {
        case E_DISTORTION: apply_distortion(NULL, off); break;
        case E_REVERB:     apply_reverb(NULL, off);     break;
        case E_DELAY:      apply_delay(NULL, off);      break;
        case E_PITCH:      apply_pitch_shift(NULL, off); break;
        case E_WAH:        apply_wah(NULL, off);        break;
        default: break;
    }
}

// Load a preset and return the new chain length
uint8_t load_preset(Preset* presets, uint8_t loc, effect_pair* effect_chain)
{
    if (loc >= NUM_PRESETS) return 0;
    preset_slot_t *s = &preset_slots[loc];
    uint8_t len = presets[loc].length;
    if (presets[loc].chain == NULL)
        len = 0;
    if (len > NUM_EFFECTS)
        len = NUM_EFFECTS;

    for (uint8_t i = 0; i < len; i++) {
        effect e = s->chain[i].effect_type;
        if ((int)e < 0 || (int)e >= N_EFFECT_TYPES) { len = i; break; }
        float *live = live_settings[e];
        memcpy(live, s->chain[i].effect_params.settings, effect_n_settings[e] * sizeof(float));
        effect_chain[i].effect_type            = e;
        effect_chain[i].effect_params.enable   = s->chain[i].effect_params.enable;
        effect_chain[i].effect_params.settings = live;
    }

    for (int e = E_DISTORTION; e < N_EFFECT_TYPES; e++)
        effect_reset_if_unused((effect)e, effect_chain, len);
    return len;
}
