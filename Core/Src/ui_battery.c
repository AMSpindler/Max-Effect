/*
 * ui_battery.c
 *
 *  Created on: Dec 9, 2026
 *      Author: aidansp
 *
 * Small battery icon (28 x 12 px) with BATTERY_NUM_BARS (3) vertical bars:
 *
 *      +------------------------+
 *      | [####] [####] [####]   |=     outline + nub
 *      +------------------------+
 *
 *   - green bars = remaining charge
 *   - one bar left: bar and outline turn red
 *   - critical (about to die): the whole icon blinks
 *   - no battery reading: grey outline, no bars
 *
 * Runs from an LVGL timer, i.e. inside lv_timer_handler() in the main loop.
 */
#include "ui_battery.h"
#include "battery.h"

#define BATT_BODY_W      26
#define BATT_BODY_H      12
#define BATT_NUB_W       2
#define BATT_NUB_H       6
#define BATT_BAR_W       6
#define BATT_BAR_H       8
#define BATT_BAR_GAP     1
#define BATT_BAR_X0      3       /* first bar, from the body's left edge */
#define BATT_BAR_Y0      2

#define BATT_UPDATE_MS   250
#define BATT_BLINK_TICKS 2       /* toggle every 2 updates = 0.5 s on / 0.5 s off */

#define COLOR_OUTLINE    0xCBD5E1
#define COLOR_BAR        0x4ADE80
#define COLOR_LOW        0xEF4444
#define COLOR_ABSENT     0x69717F

static lv_obj_t *icon;           /* container: hidden to blink */
static lv_obj_t *body;
static lv_obj_t *nub;
static lv_obj_t *bar_objs[BATTERY_NUM_BARS];

static lv_obj_t *UI_Battery_Box(lv_obj_t *parent, int x, int y, int w, int h)
{
    lv_obj_t *o = lv_obj_create(parent);

    lv_obj_remove_style_all(o);           /* no theme padding/border/radius */
    lv_obj_set_pos(o, x, y);
    lv_obj_set_size(o, w, h);
    lv_obj_set_clickable(o, false);
    lv_obj_set_scrollable(o, false);

    return o;
}

static void UI_Battery_SetOutline(uint32_t color)
{
    lv_obj_set_style_border_color(body, lv_color_hex(color), 0);
    lv_obj_set_style_bg_color(nub, lv_color_hex(color), 0);
}

static void UI_Battery_Refresh(lv_timer_t *timer)
{
    (void)timer;
    static uint8_t blink_count;
    static bool blink_on = true;

    battery_update();

    if (!battery_present())
    {
        UI_Battery_SetOutline(COLOR_ABSENT);

        for (int i = 0; i < BATTERY_NUM_BARS; i++)
            lv_obj_set_hidden(bar_objs[i], true);

        lv_obj_set_hidden(icon, false);
        return;
    }

    uint8_t bars = battery_bars();
    bool last_bar = (bars <= 1);
    uint32_t bar_color = last_bar ? COLOR_LOW : COLOR_BAR;

    UI_Battery_SetOutline(last_bar ? COLOR_LOW : COLOR_OUTLINE);

    for (int i = 0; i < BATTERY_NUM_BARS; i++)
    {
        lv_obj_set_style_bg_color(bar_objs[i], lv_color_hex(bar_color), 0);
        lv_obj_set_hidden(bar_objs[i], i >= bars);
    }

    // Blink the whole icon when the battery is about to die
    if (battery_critical())
    {
        if (++blink_count >= BATT_BLINK_TICKS)
        {
            blink_count = 0;
            blink_on = !blink_on;
        }
    }
    else
    {
        blink_count = 0;
        blink_on = true;
    }

    lv_obj_set_hidden(icon, !blink_on);
}

void UI_Battery_Init(void)
{
    lv_obj_t *layer = lv_layer_top();

    // Container (no style), aligned to the top-right corner
    icon = UI_Battery_Box(layer, 0, 0, BATT_BODY_W + BATT_NUB_W, BATT_BODY_H);

    lv_obj_align(icon, LV_ALIGN_TOP_RIGHT,
                 UI_BATTERY_X_OFS, UI_BATTERY_Y_OFS);

    // Outline
    body = UI_Battery_Box(icon, 0, 0, BATT_BODY_W, BATT_BODY_H);

    lv_obj_set_style_border_width(body, 1, 0);
    lv_obj_set_style_border_opa(body, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(body, 2, 0);

    // Terminal nub on the right
    nub = UI_Battery_Box(icon, BATT_BODY_W,
                         (BATT_BODY_H - BATT_NUB_H) / 2,
                         BATT_NUB_W, BATT_NUB_H);

    lv_obj_set_style_bg_opa(nub, LV_OPA_COVER, 0);

    // Charge bars (siblings of the outline, positioned inside it)
    for (int i = 0; i < BATTERY_NUM_BARS; i++)
    {
        bar_objs[i] = UI_Battery_Box(
            icon,
            BATT_BAR_X0 + i * (BATT_BAR_W + BATT_BAR_GAP),
            BATT_BAR_Y0,
            BATT_BAR_W, BATT_BAR_H);

        lv_obj_set_style_bg_opa(bar_objs[i], LV_OPA_COVER, 0);
        lv_obj_set_hidden(bar_objs[i], true);
    }

    // Grey outline until the first reading arrives
    UI_Battery_SetOutline(COLOR_ABSENT);

    lv_timer_create(UI_Battery_Refresh, BATT_UPDATE_MS, NULL);
}
