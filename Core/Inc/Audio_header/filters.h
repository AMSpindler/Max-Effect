/*
filters.h
Filter implementations for the audio processing system
*/

#ifndef FILTERS_H
#define FILTERS_H
#include <stdint.h>
#include <math.h>
#include "../FFT-implementation-in-C-reduced/include/fft_common.h"
#include "arm_math.h"

#define FIR
//#define IIR
// Filter types

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

typedef enum {
    FILTER_LOWPASS,
    FILTER_HIGHPASS,
    FILTER_BANDPASS,
    FILTER_BANDSTOP
} filter_type_t;

#ifdef FIR
/**
 * @brief Generates FIR coefficients at runtime for CMSIS-DSP.
 * @note  CMSIS-DSP expects coefficients in TIME-REVERSED order.
 *        This function automatically handles the time-reversal.
 */
void generate_fir_coefficients(float32_t *pCoeffs, uint16_t numTaps, filter_type_t type,
                               float32_t cutoff1_hz, float32_t cutoff2_hz, float32_t fs);

#define NUM_TAPS     105     // Must be ODD for highpass/bandstop to function correctly here
#define BLOCK_SIZE   256     // Number of samples processed per batch (based on half buffer frames)

// Memory Allocations (Must be in RAM, not Flash)
extern float32_t firCoeffsBuffer[NUM_TAPS];
extern float32_t firStateBuffer[NUM_TAPS + BLOCK_SIZE - 1]; //
extern float32_t dsp_input[BLOCK_SIZE],dsp_output[BLOCK_SIZE];

extern arm_fir_instance_f32 fir_S, fir_lpf_S, fir_hpf_S;

void update_my_FIR_filter(filter_type_t new_type, float32_t f_low, float32_t f_high, float32_t fs, arm_fir_instance_f32*_fir_S);


// Helper function to process data blocks
void Process_DSP_Block(int16_t *in_buf, int16_t *out_buf, arm_fir_instance_f32*_fir_S);
#endif

#ifdef IIR

#endif
#endif // FILTERS_H
