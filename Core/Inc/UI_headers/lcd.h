/*
 * lcd.h
 *
 *  Created on: Oct 12, 2026
 *      Author: ewan
 */

#ifndef LCD_H
#define LCD_H

#include "main.h"
#include "lvgl.h"

/* Landscape: the 240 x 280 panel is turned 90 degrees counterclockwise by
 * the controller (MADCTL in TFT_Init). */
#define TFT_WIDTH 280
#define TFT_HEIGHT 240

/* The panel's 280 visible lines sit 20 lines into the controller's 320.
 * After the row/column exchange that offset applies to columns.  It is the
 * same on both sides (320 - 280 = 40), so it is right for either direction. */
#define TFT_X_OFFSET 20

/* MADCTL: MY | MV = 90 degrees counterclockwise.  Use 0x60 (MX | MV) for
 * 90 degrees clockwise. */
#define TFT_MADCTL 0xA0

void TFT_Init(void);
void TFT_WriteCommand(uint8_t cmd);
void TFT_WriteData(uint8_t *data, uint16_t len);
void TFT_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void TFT_FillScreen(uint16_t color);

void LCD_LVGL_Init(void);



#endif /* INC_LCD_H_ */
