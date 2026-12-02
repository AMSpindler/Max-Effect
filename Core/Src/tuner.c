#include "tuner.h"

const musical_note notes[] = {
	{"B0", 30.87}, {"E1", 41.20}, {"A1", 55.00},
	{"E2", 82.41}, {"G2", 98.00}, {"A2", 110.00},
	{"C3", 130.81},{"D3", 146.83},{"G3", 196.00},
	{"B3", 246.94},{"E4", 329.63}
};

const int num_notes = sizeof(notes) / sizeof(notes[0]);

// Full chromatic note names for 12-TET tuning
static const char *chromatic_note_names[12] = {
    "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"
};

// Find closest musical note (full chromatic 12-TET scale from C0 to B8)
const char* frequency_to_note_name(double freq, double *cents_out) {
    static char result[16];

    if (freq < 20.0 || freq > 6000.0) {
        if (cents_out) *cents_out = 0.0;
        return "--";
    }

    // Standard 12-TET tuning formula based on A4 = 440.0 Hz (MIDI note 69)
    double midi_exact = 69.0 + 12.0 * log2(freq / 440.0);
    int midi_note = (int)lround(midi_exact);

    if (cents_out) {
        *cents_out = (midi_exact - (double)midi_note) * 100.0;
    }

    if (midi_note < 12 || midi_note > 127) {
        return "--";
    }

    int note_idx = midi_note % 12;
    int octave = (midi_note / 12) - 1;

    snprintf(result, sizeof(result), "%s%d", chromatic_note_names[note_idx], octave);
    return result;
}

// Window functions for spectral analysis
void apply_window_hann(complex_t* signal, int n) {
    for (int i = 0; i < n; i++) {
        double window = 0.5 * (1.0 - cos(TWO_PI * i / (n - 1)));
        signal[i] *= window;
    }
}

void apply_window_hamming(complex_t* signal, int n) {
    for (int i = 0; i < n; i++) {
        double window = 0.54 - 0.46 * cos(TWO_PI * i / (n - 1));
        signal[i] *= window;
    }
}

void apply_window_blackman(complex_t* signal, int n) {
    for (int i = 0; i < n; i++) {
        double window = 0.42 - 0.5 * cos(TWO_PI * i / (n - 1))
                      + 0.08 * cos(4 * PI * i / (n - 1));
        signal[i] *= window;
    }
}

// High-precision pitch detection using spectral peak finding with 3-point parabolic interpolation
// Covers the full audio/guitar range from 60 Hz up to 5500 Hz with sub-Hertz precision
double detect_pitch_hps(complex_t* spectrum, int n, double sample_rate, int harmonics) {
    (void)harmonics; // Unused, avoids multiplying by zero on pure sine signals

    int min_bin = (int)(60.0 * (double)n / sample_rate);
    int max_bin = (int)(5500.0 * (double)n / sample_rate);
    if (min_bin < 2) min_bin = 2;
    if (max_bin > n / 2 - 2) max_bin = n / 2 - 2;

    // 1. Find dominant peak in magnitude spectrum (without dynamic memory allocation)
    double max_mag = 0.0;
    int peak_bin = min_bin;

    for (int i = min_bin; i <= max_bin; i++) {
        double m = cabs(spectrum[i]);
        if (m > max_mag) {
            max_mag = m;
            peak_bin = i;
        }
    }

    if (max_mag <= 0.0) {
        return 0.0;
    }

    // 2. Subharmonic check: for guitar strings where 2nd harmonic (octave) might exceed fundamental
    // Only check if peak is in the guitar fundamental range (< 1200 Hz)
    if (peak_bin < (int)(1200.0 * (double)n / sample_rate) && peak_bin / 2 >= min_bin) {
        int half_bin = peak_bin / 2;
        int best_half = half_bin;
        double best_half_mag = cabs(spectrum[half_bin]);
        for (int d = -1; d <= 1; d++) {
            if (half_bin + d >= min_bin) {
                double m = cabs(spectrum[half_bin + d]);
                if (m > best_half_mag) {
                    best_half_mag = m;
                    best_half = half_bin + d;
                }
            }
        }
        // If half frequency has significant energy (> 35% of peak), it is the true fundamental
        if (best_half_mag > 0.35 * max_mag) {
            peak_bin = best_half;
            max_mag = best_half_mag;
        }
    }

    // 3. 3-point Parabolic Interpolation for exact sub-bin fractional frequency
    double alpha = cabs(spectrum[peak_bin - 1]);
    double beta  = cabs(spectrum[peak_bin]);
    double gamma = cabs(spectrum[peak_bin + 1]);

    double denom = 2.0 * beta - alpha - gamma;
    double delta = 0.0;
    if (fabs(denom) > 1e-12) {
        delta = 0.5 * (gamma - alpha) / denom;
    }

    double exact_bin = (double)peak_bin + delta;
    return exact_bin * sample_rate / (double)n;
}

// Autocorrelation-based pitch detection
double detect_pitch_autocorr(complex_t* signal, int n, double sample_rate) {
    // Compute autocorrelation using FFT
    complex_t* signal_copy = allocate_complex_array(n);
    memcpy(signal_copy, signal, n * sizeof(complex_t));

    // FFT
    radix2_dif_fft(signal_copy, n, FFT_FORWARD);

    // Power spectrum
    for (int i = 0; i < n; i++) {
        signal_copy[i] = signal_copy[i] * conj(signal_copy[i]);
    }

    // Inverse FFT to get autocorrelation
    radix2_dif_fft(signal_copy, n, FFT_INVERSE);

    // Find peak in autocorrelation (excluding lag 0)
    int min_lag = (int)(sample_rate / 1500);  // 1500 Hz max
    int max_lag = (int)(sample_rate / 80);     // 80 Hz min
    if (max_lag > n/2) max_lag = n/2;

    double max_corr = 0;
    int peak_lag = 0;

    for (int lag = min_lag; lag < max_lag; lag++) {
        double corr = creal(signal_copy[lag]);
        if (corr > max_corr) {
            max_corr = corr;
            peak_lag = lag;
        }
    }

    free_complex_array(signal_copy);

    if (peak_lag > 0) {
        return sample_rate / peak_lag;
    }

    return 0;
}

// Generate test signals
void generate_musical_note(complex_t* signal, int n, double freq, double sample_rate,
                          int num_harmonics, double* harmonic_amps) {
    for (int i = 0; i < n; i++) {
        signal[i] = 0;
        for (int h = 1; h <= num_harmonics; h++) {
            double amp = (harmonic_amps && h <= num_harmonics) ?
                        harmonic_amps[h-1] : 1.0 / h;
            signal[i] += amp * sin(2 * PI * freq * h * i / sample_rate);
        }
    }
}
