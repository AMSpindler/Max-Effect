/*
 * preset_storage.h
 *
 *  Created on: Dec 9, 2026
 *      Author: aidansp
 *
 * Keeps the user preset banks in internal flash so they survive power-off.
 * Two 8 KB sectors at the end of flash bank 1 are used alternately; the
 * linker script stops the program at 0x0807C000 so it never overlaps them.
 */
#ifndef PRESET_STORAGE_H
#define PRESET_STORAGE_H

#include <stdbool.h>

/* Restore user presets, whammy assignments and the active bank from flash.
 * Call once at boot, after the blank presets and the factory bank are set
 * up.  Returns false when nothing valid was stored (first boot). */
bool Preset_Storage_Load(void);

/* Call from the main loop.  Writes to flash shortly after the presets change,
 * but never while a preset is being edited. */
void Preset_Storage_Service(void);

#endif /* PRESET_STORAGE_H */
