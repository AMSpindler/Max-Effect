/*
tuner.h
Music Pitch Detection using FFT for tuning
including harmonic product spectrum and autocorrelation.
*/

#ifndef TUNER_H
#define TUNER_H
#include <stdint.h>
#include "include/fft_common.h"
#include "include/fft_algorithms.h"

// Musical note frequencies (A4 = 440 Hz)
typedef struct {
    const char* name;
    double frequency; // Frequency in Hz
} musical_note;

// notes for comparison for bass (4/5/6 string) and guitar strings not frets
// can add more
extern const musical_note notes[];

extern const int num_notes;

// Find closest musical note
const char* frequency_to_note_name(double freq, double *cents_out);

// Window functions for spectral analysis
void apply_window_hann(complex_t *x, int n);
void apply_window_hamming(complex_t *x, int n);
void apply_window_blackman(complex_t *x, int n);

double detect_pitch_hps(complex_t *x, int n, double fs, int harmonics);
double detect_pitch_autocorr(complex_t *x, int n, double fs);

void generate_musical_note(complex_t* signal, int n, double freq, double sample_rate,
                          int num_harmonics, double* harmonic_amps);

//
//void pitch_detection_demo() {
//	printf("Music Pitch Detection using FFT\n");
//	printf("================================\n\n");
//
//	double sample_rate = 66666.67; // base on ADC sample rate(1MHz, 12b resolution, 2.5 cycles/sample) = 66666.67 Hz
//	int n = 1024;
//	complex_t* signal = allocate_complex_array(n);
//
//	// Test 1: Pure sine wave
//	printf("Test 1: Pure Sine Wave (A4 = 440 Hz)\n");
//	printf("------------------------------------\n");
//
//	for (int i = 0; i < n; i++) {
//	  signal[i] = sin(2 * PI * 440 * i / sample_rate);
//	}
//
//	pitch_result_t result = detect_pitch_with_confidence(signal, n, sample_rate);
//	printf("Detected pitch: %.2f Hz\n", result.frequency);
//	printf("Musical note: %s\n", result.note);
//	printf("Confidence: %.1f%%\n\n", result.confidence * 100);
//
//	// Test 2: Complex tone with harmonics
//	printf("Test 2: Complex Tone (E4 with harmonics)\n");
//	printf("----------------------------------------\n");
//
//	double harmonic_amps[] = {1.0, 0.5, 0.3, 0.2, 0.1};
//	generate_musical_note(signal, n, 329.63, sample_rate, 5, harmonic_amps);
//
//	result = detect_pitch_with_confidence(signal, n, sample_rate);
//	printf("Detected pitch: %.2f Hz\n", result.frequency);
//	printf("Musical note: %s\n", result.note);
//	printf("Confidence: %.1f%%\n\n", result.confidence * 100);
//
//	// Test 3: Chord detection (challenging)
//	printf("Test 3: C Major Chord (C4, E4, G4)\n");
//	printf("-----------------------------------\n");
//
//	for (int i = 0; i < n; i++) {
//	  signal[i] = sin(2 * PI * 261.63 * i / sample_rate) +  // C4
//				 sin(2 * PI * 329.63 * i / sample_rate) +   // E4
//				 sin(2 * PI * 392.00 * i / sample_rate);    // G4
//	}
//
//	// Apply window to reduce spectral leakage
//	apply_window_hann(signal, n);
//
//	result = detect_pitch_with_confidence(signal, n, sample_rate);
//	printf("Detected pitch: %.2f Hz\n", result.frequency);
//	printf("Musical note: %s\n", result.note);
//	printf("Confidence: %.1f%%\n", result.confidence * 100);
//	printf("(Note: Chord detection is challenging - usually detects root note)\n\n");
//
//	// Test 4: Noisy signal
//	printf("Test 4: Noisy Signal (A4 with 20%% noise)\n");
//	printf("-----------------------------------------\n");
//
//	for (int i = 0; i < n; i++) {
//	  signal[i] = sin(2 * PI * 440 * i / sample_rate) +
//				 0.2 * ((double)rand() / RAND_MAX - 0.5);
//	}
//
//	result = detect_pitch_with_confidence(signal, n, sample_rate);
//	printf("Detected pitch: %.2f Hz\n", result.frequency);
//	printf("Musical note: %s\n", result.note);
//	printf("Confidence: %.1f%%\n\n", result.confidence * 100);
//
//	free_complex_array(signal);
//}

#endif // TUNER_H
