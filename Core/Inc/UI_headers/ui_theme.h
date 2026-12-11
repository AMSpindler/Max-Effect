/*
 * ui_theme.h
 *
 *  Created on: Dec 9, 2026
 *      Author: aidansp
 *
 * Shared look & feel for every screen: palette, fonts, layout constants and
 * small widget factories.  Screens should build their UI from these helpers
 * instead of hard-coding colors and sizes, so the whole pedal looks the same.
 *
 * Display: 280 x 240 landscape (panel turned 90 degrees counterclockwise,
 * see lcd.h), rounded corners.  Only input: a rotary encoder
 * (turn = move focus / change value, press = select, hold = back).
 *
 * NOTE: the Montserrat fonts contain ASCII + the LV_SYMBOL_* icons only.
 * Use LV_SYMBOL_UP / LV_SYMBOL_RIGHT etc. instead of unicode arrows or dots.
 */
#ifndef UI_THEME_H
#define UI_THEME_H

#include "lvgl.h"
#include "pedal_type.h"
#include <stdbool.h>

/* ---- Palette ------------------------------------------------------------ */
#define UI_COL_BG          0x0E1117   /* screen background                 */
#define UI_COL_SURFACE     0x1A1F2B   /* rows, cards                       */
#define UI_COL_RAISED      0x262D3B   /* tracks, inactive controls         */
#define UI_COL_ACCENT      0xA855F7   /* focus / brand purple              */
#define UI_COL_ON          0x22C55E   /* enabled / active / in tune        */
#define UI_COL_WARN        0xF59E0B   /* bypass, preset editing            */
#define UI_COL_DANGER      0xEF4444
#define UI_COL_TEXT        0xF1F5F9
#define UI_COL_TEXT_2      0x94A3B8   /* secondary text                    */
#define UI_COL_MUTED       0x64748B   /* hints, disabled                   */

/* Per-effect identity colors (used everywhere an effect is shown) */
#define UI_COL_DISTORTION  0xF97316
#define UI_COL_REVERB      0x3B82F6
#define UI_COL_DELAY       0x14B8A6
#define UI_COL_PITCH       0xEC4899
#define UI_COL_WAH         0xEAB308

/* ---- Fonts --------------------------------------------------------------
 * One text font only (flash is tight: everything must fit flash bank 1).
 * Hierarchy comes from color, CAPS and letter spacing, not from size.
 * The 48 px font is only for the tuner note and the splash. */
#define UI_FONT_BODY       (&lv_font_montserrat_14)
#define UI_FONT_SMALL      UI_FONT_BODY
#define UI_FONT_MED        UI_FONT_BODY
#define UI_FONT_TITLE      UI_FONT_BODY
#define UI_FONT_BIG        UI_FONT_BODY
#define UI_FONT_HUGE       (&lv_font_montserrat_48)

/* ---- Layout ------------------------------------------------------------- */
#define UI_SCREEN_W        280
#define UI_SCREEN_H        240
#define UI_HEADER_H        48          /* title + subtitle                   */
#define UI_FOOTER_H        22          /* hint line                          */
#define UI_SIDE_PAD        12          /* left/right margin of lists/cards   */
#define UI_CONTENT_W       (UI_SCREEN_W - 2 * UI_SIDE_PAD)
#define UI_ROW_H           36
#define UI_ROW_GAP         6
#define UI_LIST_Y          UI_HEADER_H
#define UI_LIST_H          (UI_SCREEN_H - UI_HEADER_H - UI_FOOTER_H)

/* ---- Hint texts --------------------------------------------------------- */
#define UI_HINT_LIST       "Press: select   Hold: back"
#define UI_HINT_ADJUST     "Turn: adjust   Press: done"

void UI_Theme_Init(void);

/* Color helpers */
static inline lv_color_t UI_Color(uint32_t hex) { return lv_color_hex(hex); }
lv_color_t UI_Tint(uint32_t hex, uint8_t amount);  /* hex mixed onto SURFACE, 0..255 */
lv_color_t UI_EffectColor(effect e);
uint32_t   UI_EffectColorHex(effect e);
const char *UI_EffectShort(effect e);              /* "DST", "REV", ...           */

/* Screen with header (centered title + subtitle).  Outputs may be NULL. */
lv_obj_t *UI_Screen_Create(const char *title,
                           lv_obj_t **title_out,
                           lv_obj_t **subtitle_out);

/* Hint line at the bottom of a screen; returns the label. */
lv_obj_t *UI_Footer_Create(lv_obj_t *screen, const char *text);

/* Vertical, auto-scrolling list area (focus scrolls the row into view). */
lv_obj_t *UI_List_Create(lv_obj_t *screen, int32_t y, int32_t h);

/* Selectable row: [icon] text ............ value
 * icon may be NULL; value_out may be NULL.  Added to `group` if not NULL. */
lv_obj_t *UI_Row_Create(lv_obj_t *list, lv_group_t *group,
                        const char *icon, const char *text,
                        lv_obj_t **value_out);
lv_obj_t *UI_Row_Icon(lv_obj_t *row);   /* icon label (or NULL)   */
lv_obj_t *UI_Row_Text(lv_obj_t *row);   /* main text label        */

/* Small colored square placed in front of a row's text (effect identity). */
lv_obj_t *UI_Row_AddSwatch(lv_obj_t *row, lv_color_t color);

/* Non-selectable rounded panel. */
lv_obj_t *UI_Card_Create(lv_obj_t *parent);

/* Rounded "pill" badge: tinted background, colored text. */
lv_obj_t *UI_Pill_Create(lv_obj_t *parent, const char *text, uint32_t color);
void      UI_Pill_Set(lv_obj_t *pill, const char *text, uint32_t color);

/* Round status dot. */
lv_obj_t *UI_Dot_Create(lv_obj_t *parent, int32_t size, uint32_t color);

/* Plain label with font + color. */
lv_obj_t *UI_Label_Create(lv_obj_t *parent, const lv_font_t *font,
                          uint32_t color, const char *text);

/* Label text in UPPERCASE (titles). */
void UI_Label_SetUpper(lv_obj_t *label, const char *text);

/* Horizontal value bar (0..1000); indicator is a gradient of the color. */
lv_obj_t *UI_Bar_Create(lv_obj_t *parent, int32_t w, int32_t h, uint32_t color);
void UI_Bar_SetColor(lv_obj_t *bar, uint32_t color);
void UI_Bar_SetGradient(lv_obj_t *bar, uint32_t from, uint32_t to);

/* Encoder-group helpers */
lv_group_t *UI_Group_Create(void);
void UI_Group_Step(lv_group_t *group, bool next);

#endif /* UI_THEME_H */
