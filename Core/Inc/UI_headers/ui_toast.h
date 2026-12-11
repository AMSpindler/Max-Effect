/*
 * ui_toast.h
 *
 *  Created on: Dec 9, 2026
 *      Author: aidansp
 *
 * Short confirmation message shown over any screen (top layer), e.g. when a
 * lever loads a preset.  Disappears by itself.
 */
#ifndef UI_TOAST_H
#define UI_TOAST_H

#include "lvgl.h"
#include <stdint.h>

#define UI_TOAST_MS 1500

void UI_Toast_Init(void);

/* icon may be NULL (e.g. LV_SYMBOL_OK); color is the accent hex color. */
void UI_Toast_Show(const char *icon, const char *text, uint32_t color);

/* Toast for a preset slot that was just loaded by a lever. */
void UI_Toast_PresetLoaded(uint8_t slot);

#endif /* UI_TOAST_H */
