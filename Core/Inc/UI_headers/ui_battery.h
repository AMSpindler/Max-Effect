/*
 * ui_battery.h
 *
 *  Created on: Dec 9, 2026
 *      Author: aidansp
 *
 * Battery icon in the top-right corner.  It lives on LVGL's top layer, so it
 * is drawn above every screen without changing any screen's layout.
 */
#ifndef UI_BATTERY_H
#define UI_BATTERY_H

#include "lvgl.h"

/* Offset of the icon from the top-right corner (the 240x280 panel has
 * rounded corners, so keep it a little way in). */
#ifndef UI_BATTERY_X_OFS
#define UI_BATTERY_X_OFS   (-20)
#endif
#ifndef UI_BATTERY_Y_OFS
#define UI_BATTERY_Y_OFS   9
#endif

/* Create the icon and its refresh timer.  Call once, after the display is up. */
void UI_Battery_Init(void);

#endif /* UI_BATTERY_H */
