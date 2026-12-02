#include "filters.h"
#include <stdbool.h>
#include <string.h>

#define FIR
//#define IIR


#ifdef FIR
/**
 * @brief Generates FIR coefficients at runtime for CMSIS-DSP.
 * @note  CMSIS-DSP expects coefficients in TIME-REVERSED order.
 *        This function automatically handles the time-reversal.
 */
void generate_fir_coefficients(float32_t *pCoeffs, uint16_t numTaps, filter_type_t type,
                               float32_t cutoff1_hz, float32_t cutoff2_hz, float32_t fs)
{
    int M = numTaps - 1; // Filter Order
    float32_t f_c1 = cutoff1_hz / fs;
    float32_t f_c2 = cutoff2_hz / fs;

    // Temporary buffer to hold regular forward coefficients
    float32_t tmp[numTaps];

    for (int n = 0; n < numTaps; n++) {
        // Ideal impulse response calculation
        float32_t ideal = 0.0f;
//        float32_t arg = 2.0f * M_PI * ((float32_t)n - (float32_t)M / 2.0f);

        if (n == M / 2 && (M % 2 == 0)) {
            // Handle the central division-by-zero singularity point
            switch (type) {
                case FILTER_LOWPASS:  ideal = 2.0f * f_c1; break;
                case FILTER_HIGHPASS: ideal = 1.0f - 2.0f * f_c1; break;
                case FILTER_BANDPASS: ideal = 2.0f * (f_c2 - f_c1); break;
                case FILTER_BANDSTOP: ideal = 1.0f - 2.0f * (f_c2 - f_c1); break;
            }
        } else {
            // Standard Sinc math
            float32_t n_offset = (float32_t)n - (float32_t)M / 2.0f;
            switch (type) {
                case FILTER_LOWPASS:
                    ideal = sinf(2.0f * M_PI * f_c1 * n_offset) / (M_PI * n_offset);
                    break;
                case FILTER_HIGHPASS:
                    ideal = -sinf(2.0f * M_PI * f_c1 * n_offset) / (M_PI * n_offset);
                    break;
                case FILTER_BANDPASS:
                    ideal = (sinf(2.0f * M_PI * f_c2 * n_offset) - sinf(2.0f * M_PI * f_c1 * n_offset)) / (M_PI * n_offset);
                    break;
                case FILTER_BANDSTOP:
                    ideal = (sinf(2.0f * M_PI * f_c1 * n_offset) - sinf(2.0f * M_PI * f_c2 * n_offset)) / (M_PI * n_offset);
                    break;
            }
        }

        // Apply a Hamming Window to smooth out ripples
        float32_t window = 0.54f - 0.46f * cosf(2.0f * M_PI * n / M);
        tmp[n] = ideal * window;
    }

    // Normalize bandpass peak gain to target_gain (~1.25) so resonant passband is audible & vocal
    if (type == FILTER_BANDPASS) {
        float32_t f_center_norm = (f_c1 + f_c2) * 0.5f;
        float32_t re = 0.0f, im = 0.0f;
        for (int n = 0; n < numTaps; n++) {
            float32_t angle = 2.0f * M_PI * f_center_norm * (float32_t)n;
            re += tmp[n] * cosf(angle);
            im -= tmp[n] * sinf(angle);
        }
        float32_t peak_gain = sqrtf(re * re + im * im);
        if (peak_gain > 1e-6f) {
            float32_t scale = 1.25f / peak_gain;
            for (int n = 0; n < numTaps; n++) {
                tmp[n] *= scale;
            }
        }
    }

    /*
     * CRITICAL STEP FOR CMSIS-DSP:
     * arm_fir_f32 expects the coefficients buffer to be TIME-REVERSED.
     * We populate pCoeffs backwards from our calculated tmp array.
     */
    for (int i = 0; i < numTaps; i++) {
        pCoeffs[i] = tmp[numTaps - 1 - i];
    }
}

// Memory Allocations (Must be in RAM, not Flash)
float32_t firCoeffsBuffer[NUM_TAPS];
float32_t firStateBuffer[NUM_TAPS + BLOCK_SIZE - 1];
float32_t dsp_input[BLOCK_SIZE], dsp_output[BLOCK_SIZE];
arm_fir_instance_f32 fir_S, fir_lpf_S, fir_hpf_S;

void update_my_FIR_filter(filter_type_t new_type, float32_t f_low, float32_t f_high, float32_t fs, arm_fir_instance_f32*_fir_S)
{
    static bool fir_initialized = false;

    // 1. Calculate the new math on-the-fly (updates firCoeffsBuffer)
    generate_fir_coefficients(firCoeffsBuffer, NUM_TAPS, new_type, f_low, f_high, fs);

    // 2. Only on initial setup, clear state and configure CMSIS instance
    if (!fir_initialized) {
        memset(firStateBuffer, 0, sizeof(firStateBuffer));
        arm_fir_init_f32(_fir_S, NUM_TAPS, firCoeffsBuffer, firStateBuffer, BLOCK_SIZE);
        fir_initialized = true;
    }
    // fir_S.pCoeffs already points to firCoeffsBuffer, so updating coefficients in-place
    // while keeping firStateBuffer preserves sample continuity without clicks or pops.
}

// Helper function to process data blocks
void Process_DSP_Block(int16_t *in_buf, int16_t *out_buf, arm_fir_instance_f32*_fir_S) {
    // 1. Scale integer  values (−32768 to 32767) to float (-1.0 to 1.0)
    for (uint16_t i = 0; i < BLOCK_SIZE; i++) {
        dsp_input[i] = in_buf[i] / 32768.0f;
    }

    // 2. RUN THE OPTIMIZED FIR FILTER (Processes an entire block in microseconds)
    arm_fir_f32(_fir_S, dsp_input, dsp_output, BLOCK_SIZE); //

    // 3. Rescale and convert float back to 16-bit Integer for the DAC
    for (uint16_t i = 0; i < BLOCK_SIZE; i++) {
    	float32_t out = dsp_output[i] * 32768.0f;
        // Clamp bounds to prevent overflow wrapping distortions
        if (out > 32767) out = 32767;
        if (out < -32768) out = -32768;

        out_buf[i] = (int16_t)(out);
    }
}
#endif

#ifdef IIR

#endif

