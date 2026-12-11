/*
 * factory_presets.h
 *
 *  Created on: Dec 9, 2026
 *      Author: aidansp
 *
 * Read-only "Factory" preset bank (bank index FACTORY_BANK).  Six presets,
 * one per lever position, built from the existing effects with fixed values.
 * They are saved into the normal preset storage at start-up, so the levers,
 * the Play screen and the whammy bar treat them like any other bank; the
 * Presets UI just never opens the editor for them.
 */

#ifndef FACTORY_PRESETS_H
#define FACTORY_PRESETS_H

#include <stdint.h>
#include <stdbool.h>
#include "pedal_type.h"

/* Fill the FACTORY_BANK slots of presets[].  Call once from presets_init(),
 * before the audio starts. */
void factory_presets_init(void);

/* Display name of the factory preset on lever input 0..NUM_LEVER_INPUTS-1. */
const char *factory_preset_name(uint8_t lever);

/* True if a preset slot belongs to the factory bank. */
static inline bool factory_is_slot(int slot)
{
    return slot >= FACTORY_BANK * NUM_LEVER_INPUTS &&
           slot <  (FACTORY_BANK + 1) * NUM_LEVER_INPUTS;
}

#endif /* FACTORY_PRESETS_H */
