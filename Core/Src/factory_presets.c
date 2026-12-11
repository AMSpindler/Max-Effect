/*
 * factory_presets.c
 *
 *  Created on: Dec 9, 2026
 *      Author: aidansp
 *
 * Preconfigured demo presets: common combinations of the existing effects.
 * Edit the table below to change the sounds.  Values use the same settings
 * layouts as the Effects menu (see pedal_type.h):
 *
 *   Distortion {gain dB 0..40, level dB -40..0}
 *   Reverb     {room 0.7..0.98, damp 0.1..0.5, mix 0..1 (dry..wet), gain dB 0..60}
 *   Delay      {blend 0..1, sustain 0..1.1, time 50..672 ms, record 0.1..2,
 *               tone 1739..17392 Hz, wow/flutter 0..1}
 *   Pitch      {octave -1..1, feedback 0..0.9}
 *   Wah        {position 0..100, mix 0..1 (dry..wet), gain dB 0..60}
 *
 * Effects are listed in processing order.  Effects not listed are stored
 * disabled, the same way blank user presets are.
 */

#include "factory_presets.h"
#include "pedal_effect.h"
#include <string.h>

extern Preset presets[NUM_PRESETS];
extern effect preset_whammy_targets[NUM_PRESETS];
extern bool preset_whammy_auto_enabled[NUM_PRESETS];

typedef struct {
    effect type;
    float  settings[PEDAL_MAX_SETTINGS];
} factory_fx_t;

typedef struct {
    const char  *name;
    uint8_t      count;               /* number of enabled effects below */
    factory_fx_t fx[NUM_EFFECTS];
    effect       whammy;              /* what the bar controls (E_BYPASS = off) */
} factory_preset_t;

/* Index = lever input: L1 Up, L1 Down, L2 Up, L2 Down, L3 Up, L3 Down.
 * Each preset has one signature sound so a lever flick is obviously
 * different: almost dry, slapback, echo lead, dry high gain, ambient wash,
 * and wah. */
static const factory_preset_t factory_presets[NUM_LEVER_INPUTS] = {
    /* Nearly dry: smallest, dark room.  Bar changes the reverb damping. */
    {   "Clean", 1, {
            { E_REVERB,     { 0.70f, 0.40f, 0.45f, 1.0f } },
        }, E_REVERB },

    /* Light gain with a short slapback echo, no reverb. */
    {   "Crunch", 2, {
            { E_DISTORTION, { 14.0f, -10.0f } },
            { E_DELAY,      { 0.35f, 0.10f, 110.0f, 1.0f, 6000.0f, 0.05f } },
        }, E_DISTORTION },

    /* High gain, long repeats and reverb.  Bar bends the pitch. */
    {   "Lead", 4, {
            { E_PITCH,      { 0.0f, 0.0f } },
            { E_DISTORTION, { 32.0f, -22.0f } },
            { E_DELAY,      { 0.40f, 0.45f, 420.0f, 0.8f, 4500.0f, 0.10f } },
            { E_REVERB,     { 0.85f, 0.30f, 0.50f, 2.0f } },
        }, E_PITCH },

    /* Full gain, completely dry and tight. */
    {   "Metal", 1, {
            { E_DISTORTION, { 40.0f, -15.0f } },
        }, E_BYPASS },

    /* No gain: long dark echoes into a huge reverb.  Bar changes the
     * reverb damping (bright <-> dark tail). */
    {   "Ambient", 2, {
            { E_DELAY,      { 0.55f, 0.75f, 600.0f, 0.8f, 2600.0f, 0.35f } },
            { E_REVERB,     { 0.97f, 0.15f, 0.70f, 4.0f } },
        }, E_REVERB },

    /* Wah into drive.  The bar works as the wah pedal. */
    {   "Wah", 2, {
            { E_WAH,        { 50.0f, 0.90f, 0.0f } },
            { E_DISTORTION, { 22.0f, -16.0f } },
        }, E_WAH },
};

static const effect all_effects[] = {
    E_DISTORTION, E_REVERB, E_DELAY, E_PITCH, E_WAH
};

_Static_assert(sizeof all_effects / sizeof all_effects[0] == NUM_EFFECTS,
               "all_effects[] must list every effect");

static bool factory_uses(const factory_preset_t *fp, effect e)
{
    for (uint8_t i = 0; i < fp->count; i++)
        if (fp->fx[i].type == e) return true;
    return false;
}

void factory_presets_init(void)
{
    for (uint8_t lever = 0; lever < NUM_LEVER_INPUTS; lever++)
    {
        const factory_preset_t *fp = &factory_presets[lever];

        effect_pair chain[NUM_EFFECTS];
        float values[NUM_EFFECTS][PEDAL_MAX_SETTINGS];
        uint8_t len = 0;

        /* Enabled effects, in processing order. */
        for (uint8_t i = 0; i < fp->count && len < NUM_EFFECTS; i++, len++)
        {
            memcpy(values[len], fp->fx[i].settings, sizeof values[len]);
            chain[len].effect_type = fp->fx[i].type;
            chain[len].effect_params.enable = true;
            chain[len].effect_params.settings = values[len];
        }

        /* Remaining effects, disabled, with the default values. */
        for (uint8_t i = 0; i < NUM_EFFECTS && len < NUM_EFFECTS; i++)
        {
            effect e = all_effects[i];
            if (factory_uses(fp, e))
                continue;

            memcpy(values[len], pedal_settings(e), sizeof values[len]);
            chain[len].effect_type = e;
            chain[len].effect_params.enable = false;
            chain[len].effect_params.settings = values[len];
            len++;
        }

        uint8_t slot = FACTORY_BANK * NUM_LEVER_INPUTS + lever;

        save_preset(presets, slot, chain, len);
        preset_whammy_targets[slot] = fp->whammy;
        preset_whammy_auto_enabled[slot] = false;
    }
}

const char *factory_preset_name(uint8_t lever)
{
    return lever < NUM_LEVER_INPUTS ? factory_presets[lever].name : "";
}
