/*
pedal_effect.h
Effect suite based on pedal types, parameters, and preset definitions for the system
*/

#ifndef PEDAL_EFFECT_H
#define PEDAL_EFFECT_H

#include <stdint.h>
#include <stdbool.h>
#include "include/fft_common.h"
#include "include/fft_algorithms.h"
#include "pedal_type.h"
#include "filters.h"
#include "effect_utl.h"
#include "tuner.h"
#include "ui_tuner.h"


#define AUDIO_BLOCK_N 64   /* samples per audio block; must equal FRAMES in audio_codec.h */
#define TUNE_N        2048
/*
 * Call ONCE from main() before the audio loop starts.
 */
void pedal_effects_init(void);

// Functions that apply specific pedal effects to an input signal
void apply_bypass(int16_t* signal);
void apply_distortion(int16_t* signal, params p);

/* Distortion clip shapes.  Select with distortion_set_shape() (default TANH). */
typedef enum {
    DIST_SHAPE_TANH,        /* smooth tanh: classic overdrive                 */
    DIST_SHAPE_ALGEBRAIC,   /* x/sqrt(1+x^2): softer knee, more open sounding  */
    DIST_SHAPE_HARD,        /* hard clip: fuzz / metal                         */
    DIST_SHAPE_TUBE,        /* asymmetric tanh: even harmonics, tube-like      */
    DIST_SHAPE_COUNT
} dist_shape_t;
void distortion_set_shape(dist_shape_t shape);
void apply_reverb(int16_t* signal, params p);
void apply_delay(int16_t* signal, params p);
void apply_pitch_shift(int16_t* signal, params p);
void apply_wah(int16_t* signal, params p);

// Functions to modify the effect chain
uint8_t insert_effect(effect e, params p, effect_pair* effect_chain, uint8_t loc, uint8_t chain_length);
uint8_t append_effect(effect e, params p, effect_pair* effect_chain, uint8_t chain_length);
uint8_t remove_effect(effect_pair* effect_chain, uint8_t loc, uint8_t chain_length);
void update_effect(effect e, params p, effect_pair* effect_chain, uint8_t loc);
void toggle_effect(effect_pair* effect_chain, uint8_t loc);
void apply_effect_chain(int16_t* signal, effect_pair* effect_chain, uint8_t chain_length, bool tuner,complex_t *tune_signal);

/* Tuner: the audio path only collects samples into tune_signal[].  Call
 * tuner_process() from the MAIN LOOP (never from the audio interrupt):
 *     if (tuner_frame_ready()) tuner_process(tune_signal);              */
bool tuner_frame_ready(void);
void tuner_process(complex_t *tune_signal);

// Preset management
/* Presets are real copies: effect types, enable flags AND the settings values.
 * (They used to store a pointer to the live chain, so a "saved" preset changed
 * whenever the chain did.)  Call both from the MAIN LOOP with interrupts off,
 * never from an interrupt handler - see main_presets_snippet.c.
 * loc >= NUM_PRESETS is ignored; loading an empty slot gives an empty chain (0). */
#ifndef NUM_PRESETS
#define NUM_PRESETS 3
#endif
#define PEDAL_MAX_SETTINGS 6
void save_preset(Preset* presets, uint8_t loc, effect_pair* effect_chain, uint8_t chain_length);
void preset_clear(Preset* presets, uint8_t loc);   /* blank: all effects off, defaults */
uint8_t load_preset(Preset* presets, uint8_t loc, effect_pair* effect_chain);

/* The settings array each effect type uses after a preset load (one per
 * effect type; it holds PEDAL_MAX_SETTINGS floats).  Use it instead of your own
 * static arrays so the UI, the whammy bar and the presets all edit the same values. */
float *pedal_settings(effect e);

#endif // PEDAL_EFFECT_H
