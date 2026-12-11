/*
 * ui_tuner.c
 *
 *  Created on: Nov 8, 2026
 *      Author: ewan
 *
 *                    TUNER
 *                  110.02 Hz               <- subtitle (or "Play a string")
 *     .-----.
 *    (  A2   )      ( Flat 12c ^ )          <- note in a glowing badge (left),
 *     '-----'          Tune up                 status pill + hint (right)
 *     |    |    |   [|]   |    |    |      <- cents scale, green center zone
 *    FLAT                          SHARP
 *
 * Colors: green = in tune (+-2 cents), amber = close (+-15), red = far off.
 */

#include "ui_tuner.h"
#include "ui_theme.h"
#include "tuner.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#define TUNER_IN_TUNE_CENTS  2
#define TUNER_CLOSE_CENTS    15
#define TUNER_BADGE_X        20
#define TUNER_BADGE_Y        52
#define TUNER_BADGE_SIZE     104
/* Status pill + hint are centered in the space right of the badge
 * (offset from the screen center). */
#define TUNER_STATUS_X       56
#define TUNER_STATUS_Y       80
#define TUNER_SCALE_W        200      /* -50..+50 cents across this width */
#define TUNER_SCALE_Y        174
#define TUNER_NEEDLE_Y       (TUNER_SCALE_Y - 16)
#define TUNER_NEEDLE_MS      80

static lv_obj_t *tuner_screen = NULL;
static lv_obj_t *tuner_subtitle = NULL;
static lv_obj_t *tuner_badge = NULL;
static lv_obj_t *tuner_note_label = NULL;
static lv_obj_t *tuner_status_pill = NULL;
static lv_obj_t *tuner_hint = NULL;
static lv_obj_t *tuner_needle = NULL;

static int32_t needle_x = 0;

static void UI_Tuner_MoveNeedle(int32_t x)
{
    if (x == needle_x)
        return;

    // Short glide so the needle doesn't jitter between readings
    lv_anim_delete(tuner_needle, NULL);

    lv_anim_t a;

    lv_anim_init(&a);
    lv_anim_set_var(&a, tuner_needle);
    lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_obj_set_x);
    lv_anim_set_values(&a, needle_x, x);
    lv_anim_set_duration(&a, TUNER_NEEDLE_MS);
    lv_anim_start(&a);

    needle_x = x;
}

// Badge, note and needle all follow the accuracy color
static void UI_Tuner_SetColor(uint32_t color)
{
    lv_color_t c = lv_color_hex(color);

    lv_obj_set_style_text_color(tuner_note_label, c, 0);

    lv_obj_set_style_border_color(tuner_badge, c, 0);
    lv_obj_set_style_shadow_color(tuner_badge, c, 0);
    lv_obj_set_style_bg_color(tuner_badge,
        lv_color_mix(c, lv_color_hex(UI_COL_BG), 60), 0);

    lv_obj_set_style_bg_color(tuner_needle, c, 0);
    lv_obj_set_style_shadow_color(tuner_needle, c, 0);
}

void UI_Tuner_Init(void)
{
    tuner_screen = UI_Screen_Create("Tuner", NULL, &tuner_subtitle);

    // Note badge: round, tinted, glowing ring
    tuner_badge = lv_obj_create(tuner_screen);
    lv_obj_remove_style_all(tuner_badge);
    lv_obj_set_size(tuner_badge, TUNER_BADGE_SIZE, TUNER_BADGE_SIZE);
    lv_obj_set_style_radius(tuner_badge, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(tuner_badge, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_grad_color(tuner_badge, lv_color_hex(UI_COL_BG), 0);
    lv_obj_set_style_bg_grad_dir(tuner_badge, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_border_width(tuner_badge, 3, 0);
    lv_obj_set_style_shadow_width(tuner_badge, 18, 0);
    lv_obj_set_style_shadow_opa(tuner_badge, LV_OPA_30, 0);
    lv_obj_set_scrollable(tuner_badge, false);
    lv_obj_align(tuner_badge, LV_ALIGN_TOP_LEFT, TUNER_BADGE_X, TUNER_BADGE_Y);

    // Large detected note
    tuner_note_label = UI_Label_Create(tuner_badge, UI_FONT_HUGE, UI_COL_MUTED, "--");
    lv_obj_center(tuner_note_label);

    // Green "in tune" zone behind the center of the scale
    lv_obj_t *zone = lv_obj_create(tuner_screen);
    int32_t zone_w = TUNER_SCALE_W * (2 * TUNER_IN_TUNE_CENTS + 1) / 100;

    lv_obj_remove_style_all(zone);
    lv_obj_set_size(zone, zone_w < 8 ? 8 : zone_w, 40);
    lv_obj_set_style_bg_color(zone, UI_Tint(UI_COL_ON, 90), 0);
    lv_obj_set_style_bg_opa(zone, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(zone, 4, 0);
    lv_obj_align(zone, LV_ALIGN_TOP_MID, 0, TUNER_NEEDLE_Y - 2);

    // Cents scale: a tick every 5 cents, long ticks every 25
    lv_obj_t *scale = lv_scale_create(tuner_screen);

    lv_obj_set_size(scale, TUNER_SCALE_W, 24);
    lv_obj_align(scale, LV_ALIGN_TOP_MID, 0, TUNER_SCALE_Y);
    lv_scale_set_mode(scale, LV_SCALE_MODE_HORIZONTAL_TOP);
    lv_scale_set_range(scale, -50, 50);
    lv_scale_set_total_tick_count(scale, 21);
    lv_scale_set_major_tick_every(scale, 5);
    lv_scale_set_label_show(scale, false);

    lv_obj_set_style_line_color(scale, lv_color_hex(UI_COL_RAISED), LV_PART_MAIN);
    lv_obj_set_style_line_width(scale, 2, LV_PART_MAIN);
    lv_obj_set_style_line_color(scale, lv_color_hex(UI_COL_MUTED), LV_PART_ITEMS);
    lv_obj_set_style_line_width(scale, 2, LV_PART_ITEMS);
    lv_obj_set_style_length(scale, 6, LV_PART_ITEMS);
    lv_obj_set_style_line_color(scale, lv_color_hex(UI_COL_TEXT_2), LV_PART_INDICATOR);
    lv_obj_set_style_line_width(scale, 2, LV_PART_INDICATOR);
    lv_obj_set_style_length(scale, 12, LV_PART_INDICATOR);

    // Flat / Sharp labels
    lv_obj_t *flat_label = UI_Label_Create(tuner_screen, UI_FONT_SMALL, UI_COL_MUTED, "FLAT");
    lv_obj_set_style_text_letter_space(flat_label, 1, 0);
    lv_obj_align(flat_label, LV_ALIGN_TOP_MID, -TUNER_SCALE_W / 2 + 16, TUNER_SCALE_Y + 24);

    lv_obj_t *sharp_label = UI_Label_Create(tuner_screen, UI_FONT_SMALL, UI_COL_MUTED, "SHARP");
    lv_obj_set_style_text_letter_space(sharp_label, 1, 0);
    lv_obj_align(sharp_label, LV_ALIGN_TOP_MID, TUNER_SCALE_W / 2 - 22, TUNER_SCALE_Y + 24);

    // Moving needle with a soft glow
    tuner_needle = lv_obj_create(tuner_screen);
    lv_obj_remove_style_all(tuner_needle);
    lv_obj_set_size(tuner_needle, 6, 36);
    lv_obj_set_style_bg_opa(tuner_needle, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(tuner_needle, 3, 0);
    lv_obj_set_style_shadow_width(tuner_needle, 10, 0);
    lv_obj_set_style_shadow_opa(tuner_needle, LV_OPA_50, 0);
    lv_obj_align(tuner_needle, LV_ALIGN_TOP_MID, 0, TUNER_NEEDLE_Y);

    // Tuning status (right of the badge) and what to do about it
    tuner_status_pill = UI_Pill_Create(tuner_screen, "", UI_COL_MUTED);
    lv_obj_set_style_pad_hor(tuner_status_pill, 10, 0);
    lv_obj_set_style_pad_ver(tuner_status_pill, 4, 0);
    lv_obj_align(tuner_status_pill, LV_ALIGN_TOP_MID, TUNER_STATUS_X, TUNER_STATUS_Y);

    tuner_hint = UI_Label_Create(tuner_screen, UI_FONT_SMALL, UI_COL_TEXT_2, "");
    lv_obj_set_width(tuner_hint, 120);
    lv_obj_set_style_text_align(tuner_hint, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(tuner_hint, LV_ALIGN_TOP_MID, TUNER_STATUS_X, TUNER_STATUS_Y + 32);

    UI_Footer_Create(tuner_screen, "Press or hold: exit");

    UI_Tuner_SetFrequency(0.0);
}

lv_obj_t *UI_Tuner_GetScreen(void)
{
    return tuner_screen;
}

void UI_Tuner_SetFrequency(double freq)
{
    if (tuner_note_label == NULL || tuner_subtitle == NULL)
        return;

    if (!(freq > 0.0 && freq <= 10000.0))
    {
        lv_label_set_text(tuner_note_label, "--");
        lv_label_set_text(tuner_subtitle, "Play a single string");
        UI_Tuner_SetColor(UI_COL_MUTED);
        UI_Pill_Set(tuner_status_pill, "Listening...", UI_COL_MUTED);
        lv_label_set_text(tuner_hint, "");
        UI_Tuner_MoveNeedle(0);
        return;
    }

    // Get note name and cents deviation
    double cents_offset = 0.0;
    const char *note = frequency_to_note_name(freq, &cents_offset); //using donovan function

    lv_label_set_text(tuner_note_label, note);

    int cents = (int)round(cents_offset);

    // Frequency display
    uint32_t hz100 = (uint32_t)(freq * 100.0 + 0.5);
    lv_label_set_text_fmt(tuner_subtitle, "%lu.%02lu Hz",
                          (unsigned long)(hz100 / 100),
                          (unsigned long)(hz100 % 100));

    // Update tuning status
    int off = cents < 0 ? -cents : cents;
    uint32_t color = off <= TUNER_IN_TUNE_CENTS ? UI_COL_ON
                   : off <= TUNER_CLOSE_CENTS   ? UI_COL_WARN
                   : UI_COL_DANGER;

    UI_Tuner_SetColor(color);

    // Short pill (fits right of the badge) + a plain hint underneath
    char status[40];
    const char *hint;

    if (off <= TUNER_IN_TUNE_CENTS)
    {
        lv_snprintf(status, sizeof status, LV_SYMBOL_OK "  IN TUNE");
        hint = "Perfect";
    }
    else if (cents < 0)
    {
        lv_snprintf(status, sizeof status, "Flat %dc " LV_SYMBOL_UP, off);
        hint = "Tune up";
    }
    else
    {
        lv_snprintf(status, sizeof status, "Sharp %dc " LV_SYMBOL_DOWN, off);
        hint = "Tune down";
    }

    UI_Pill_Set(tuner_status_pill, status, color);
    lv_label_set_text(tuner_hint, hint);

    // Needle position: -50 to +50 cents across the scale
    if (cents < -50) cents = -50;
    if (cents > 50) cents = 50;

    UI_Tuner_MoveNeedle(cents * (TUNER_SCALE_W / 2) / 50);
}
