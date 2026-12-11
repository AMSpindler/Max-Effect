/*
 * ui_toast.c
 *
 *  Created on: Dec 9, 2026
 *      Author: aidansp
 *
 * One reusable toast on lv_layer_top(), above the bottom hint line.
 */
#include "ui_toast.h"
#include "ui_theme.h"
#include "pedal_type.h"
#include "factory_presets.h"

static lv_obj_t *toast = NULL;
static lv_obj_t *toast_label = NULL;
static lv_timer_t *toast_timer = NULL;

static void UI_Toast_AnimY(void *obj, int32_t v)
{
    lv_obj_set_style_translate_y(obj, v, 0);
}

static void UI_Toast_Hide(lv_timer_t *timer)
{
    (void)timer;

    lv_obj_set_hidden(toast, true);
    lv_timer_pause(toast_timer);
}

void UI_Toast_Init(void)
{
    if (toast != NULL)
        return;

    toast = lv_obj_create(lv_layer_top());

    lv_obj_remove_style_all(toast);
    lv_obj_set_size(toast, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_style_max_width(toast, 210, 0);
    lv_obj_set_style_bg_color(toast, lv_color_hex(UI_COL_RAISED), 0);
    lv_obj_set_style_bg_opa(toast, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(toast, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_width(toast, 2, 0);
    lv_obj_set_style_shadow_width(toast, 8, 0);
    lv_obj_set_style_shadow_opa(toast, LV_OPA_40, 0);
    lv_obj_set_style_pad_hor(toast, 14, 0);
    lv_obj_set_style_pad_ver(toast, 7, 0);
    lv_obj_set_scrollable(toast, false);
    lv_obj_set_clickable(toast, false);
    lv_obj_align(toast, LV_ALIGN_BOTTOM_MID, 0, -30);

    toast_label = UI_Label_Create(toast, UI_FONT_BODY, UI_COL_TEXT, "");
    lv_label_set_long_mode(toast_label, LV_LABEL_LONG_MODE_DOTS);
    lv_obj_set_style_max_width(toast_label, 182, 0);

    lv_obj_set_hidden(toast, true);

    toast_timer = lv_timer_create(UI_Toast_Hide, UI_TOAST_MS, NULL);
    lv_timer_pause(toast_timer);
}

void UI_Toast_Show(const char *icon, const char *text, uint32_t color)
{
    if (toast == NULL)
        UI_Toast_Init();

    if (icon != NULL)
        lv_label_set_text_fmt(toast_label, "%s  %s", icon, text);
    else
        lv_label_set_text(toast_label, text);

    lv_obj_set_style_border_color(toast, lv_color_hex(color), 0);
    lv_obj_set_style_shadow_color(toast, lv_color_hex(color), 0);
    lv_obj_set_hidden(toast, false);
    lv_obj_align(toast, LV_ALIGN_BOTTOM_MID, 0, -30);

    // Slide up a little. No opacity fade: object opacity needs a 24 KB
    // ARGB8888 layer per chunk, and a failed alloc leaves stale pixels.
    lv_anim_delete(toast, NULL);

    lv_anim_t a;

    lv_anim_init(&a);
    lv_anim_set_var(&a, toast);
    lv_anim_set_duration(&a, 150);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);

    lv_anim_set_exec_cb(&a, UI_Toast_AnimY);
    lv_anim_set_values(&a, 12, 0);
    lv_anim_start(&a);

    lv_timer_reset(toast_timer);
    lv_timer_resume(toast_timer);
}

void UI_Toast_PresetLoaded(uint8_t slot)
{
    if (slot >= NUM_PRESETS)
        return;

    uint8_t bank = slot / NUM_LEVER_INPUTS;
    uint8_t lever = slot % NUM_LEVER_INPUTS;

    char text[48];

    if (bank == FACTORY_BANK)
    {
        lv_snprintf(text, sizeof text, "%s", factory_preset_name(lever));
    }
    else
    {
        lv_snprintf(text, sizeof text, "Bank %d  Lever %d %s",
                    bank + 1, lever / 2 + 1,
                    (lever % 2 == 0) ? LV_SYMBOL_UP : LV_SYMBOL_DOWN);
    }

    UI_Toast_Show(LV_SYMBOL_PLAY, text, UI_COL_ON);
}
