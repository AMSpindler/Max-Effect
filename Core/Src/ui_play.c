/*
 * ui_play.c
 *
 *  Created on: Dec 2, 2026
 *      Author: ewan
 */
#include "ui_play.h"
#include "pedal_type.h"
#include "main.h"
#include "whammy.h"

extern uint8_t chain_length;
extern effect_pair effect_chain[NUM_EFFECTS];

extern int8_t active_preset_bank;
extern int8_t active_preset_slot;
extern volatile bool bypass_mode;

extern void Clear_Live_Effects(void);

#define PLAY_MAX_EFFECTS 5

static lv_obj_t *play_screen = NULL;
static lv_group_t *play_group = NULL;

static lv_obj_t *mode_label;
static lv_obj_t *lever_label;

static lv_obj_t *effect_rows[PLAY_MAX_EFFECTS];
static lv_obj_t *effect_labels[PLAY_MAX_EFFECTS];
static lv_obj_t *effect_dots[PLAY_MAX_EFFECTS];

static lv_obj_t *clean_label;
static lv_obj_t *whammy_label;
static lv_obj_t *whammy_dot;

static lv_obj_t *bypass_button;
static lv_obj_t *bypass_label;
static lv_obj_t *back_button;


// Convert DSP effect enum into display name
static const char *UI_Play_EffectName(effect e)
{
    switch (e)
    {
        case E_DISTORTION: return "Distortion";
        case E_REVERB:     return "Reverb";
        case E_DELAY:      return "Delay";
        case E_PITCH:      return "Pitch";
        case E_WAH:        return "Wah";

        default:           return "";
    }
}


// Refresh the currently playing chain
void UI_Play_Refresh(void)
{
    if (play_screen == NULL)
        return;

    if (lv_screen_active() != play_screen)
        return;

    // Display current operating mode
    if (active_preset_bank >= 0)
    {
        lv_label_set_text_fmt(
            mode_label,
            "Preset %d",
            active_preset_bank + 1);
    }
    else
    {
        lv_label_set_text(
            mode_label, "Manual Mode");
    }

    // Display currently loaded lever
    if (active_preset_slot >= 0)
    {
        int bank =
            active_preset_slot / NUM_LEVER_INPUTS;

        int lever =
            active_preset_slot % NUM_LEVER_INPUTS;

        if (bank == active_preset_bank)
        {
            lv_label_set_text_fmt(
                lever_label,
                "Lever %d %s",
                lever / 2 + 1,
                lever % 2 == 0 ? "Up" : "Down");
        }
        else
        {
            lv_label_set_text_fmt(
                lever_label,
                "Preview P%d - L%d %s",
                bank + 1,
                lever / 2 + 1,
                lever % 2 == 0 ? "Up" : "Down");
        }
    }
    else if (active_preset_bank >= 0)
    {
        lv_label_set_text(
            lever_label, "Select a lever");
    }
    else
    {
        lv_label_set_text(
            lever_label,
            bypass_mode ? "Bypassed" : "Live Effects");
    }

    // Display enabled effects in processing order
    int row = 0;

    for (int i = 0;
         i < chain_length && row < PLAY_MAX_EFFECTS;
         i++)
    {
        if (!effect_chain[i].effect_params.enable)
            continue;

        effect e = effect_chain[i].effect_type;

        if (e == E_BYPASS)
            continue;

        lv_label_set_text_fmt(
            effect_labels[row],
            "%d.  %s",
            row + 1,
            UI_Play_EffectName(e));

        // Gray out effects during manual bypass
        lv_obj_set_style_text_color(
            effect_labels[row],
            lv_color_hex(
                bypass_mode ? 0x69717F : 0xFFFFFF),
            0);

        lv_obj_set_style_bg_color(
            effect_dots[row],
            lv_color_hex(
                bypass_mode ? 0x384153 : 0x4ADE80),
            0);

        lv_obj_remove_flag(
            effect_rows[row],
            LV_OBJ_FLAG_HIDDEN);

        row++;
    }

    // Hide unused rows
    for (int i = row; i < PLAY_MAX_EFFECTS; i++)
    {
        lv_obj_add_flag(
            effect_rows[i],
            LV_OBJ_FLAG_HIDDEN);
    }

    // Show clean signal message if no effects
    if (row == 0)
    {
        lv_obj_remove_flag(
            clean_label, LV_OBJ_FLAG_HIDDEN);
    }
    else
    {
        lv_obj_add_flag(
            clean_label, LV_OBJ_FLAG_HIDDEN);
    }

    // Display current whammy assignment
    effect target = whammy_get_target();
    bool target_enabled = false;

    for (int i = 0; i < chain_length; i++)
    {
        if (target != E_BYPASS &&
            effect_chain[i].effect_type == target &&
            effect_chain[i].effect_params.enable &&
            effect_chain[i].effect_params.settings != NULL)
        {
            target_enabled = true;
            break;
        }
    }

    const char *target_name = UI_Play_EffectName(target);

    if (target == E_BYPASS || target_name[0] == '\0')
        lv_label_set_text(whammy_label, "Whammy: Off");
    else
        lv_label_set_text_fmt(
            whammy_label, "Whammy: %s", target_name);

    bool whammy_active = target_enabled && !bypass_mode;

    lv_obj_set_style_text_color(
        whammy_label,
        lv_color_hex(whammy_active ? 0xC084FC : 0x69717F),
        0);

    lv_obj_set_style_bg_color(
        whammy_dot,
        lv_color_hex(whammy_active ? 0x4ADE80 : 0x384153),
        0);

    // Update bypass button based on operating mode
    if (active_preset_bank < 0)
    {
        lv_label_set_text(
            bypass_label,
            bypass_mode ? "Bypass: ON" : "Bypass: OFF");

        lv_obj_set_style_text_color(
            bypass_label,
            lv_color_hex(
                bypass_mode ? 0xFBBF24 : 0xFFFFFF),
            0);
    }
    else
    {
        lv_label_set_text(
            bypass_label, "Bypass");

        lv_obj_set_style_text_color(
            bypass_label,
            lv_color_hex(0xFFFFFF),
            0);
    }
}


// Initialize performance screen
void UI_Play_Init(void)
{
    play_screen = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        play_screen, lv_color_hex(0x151D29), 0);

    lv_obj_set_scrollable(play_screen, false);

    // Title
    lv_obj_t *title = lv_label_create(play_screen);

    lv_label_set_text(title, "Play");

    lv_obj_set_style_text_color(
        title, lv_color_hex(0xFFFFFF), 0);

    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 8);

    // Current mode
    mode_label = lv_label_create(play_screen);

    lv_obj_set_style_text_color(
        mode_label, lv_color_hex(0xA858C4), 0);

    lv_obj_align(
        mode_label, LV_ALIGN_TOP_MID, 0, 30);

    // Current lever
    lever_label = lv_label_create(play_screen);

    lv_obj_set_style_text_color(
        lever_label, lv_color_hex(0xCBD5E1), 0);

    lv_obj_align(
        lever_label, LV_ALIGN_TOP_MID, 0, 49);

    // Create five effect rows
    for (int i = 0; i < PLAY_MAX_EFFECTS; i++)
    {
        effect_rows[i] = lv_obj_create(play_screen);

        lv_obj_set_size(effect_rows[i], 200, 21);

        lv_obj_align(
            effect_rows[i],
            LV_ALIGN_TOP_MID,
            0, 70 + i * 23);

        lv_obj_set_style_bg_color(
            effect_rows[i],
            lv_color_hex(0x293344), 0);

        lv_obj_set_style_border_width(
            effect_rows[i], 0, 0);

        lv_obj_set_style_radius(
            effect_rows[i], 5, 0);

        lv_obj_set_style_pad_all(
            effect_rows[i], 0, 0);

        lv_obj_set_scrollable(
            effect_rows[i], false);

        // Effect name and order
        effect_labels[i] =
            lv_label_create(effect_rows[i]);

        lv_obj_set_style_text_color(
            effect_labels[i],
            lv_color_hex(0xFFFFFF), 0);

        lv_obj_align(
            effect_labels[i],
            LV_ALIGN_LEFT_MID, 10, 0);

        // Green active indicator
        effect_dots[i] =
            lv_obj_create(effect_rows[i]);

        lv_obj_set_size(effect_dots[i], 10, 10);

        lv_obj_set_style_radius(
            effect_dots[i], LV_RADIUS_CIRCLE, 0);

        lv_obj_set_style_border_width(
            effect_dots[i], 0, 0);

        lv_obj_set_style_bg_opa(
            effect_dots[i], LV_OPA_COVER, 0);

        lv_obj_set_style_bg_color(
            effect_dots[i],
            lv_color_hex(0x4ADE80), 0);

        lv_obj_align(
            effect_dots[i],
            LV_ALIGN_RIGHT_MID, -10, 0);

        lv_obj_set_scrollable(
            effect_dots[i], false);

        lv_obj_add_flag(
            effect_rows[i], LV_OBJ_FLAG_HIDDEN);
    }

    // Clean signal message
    clean_label = lv_label_create(play_screen);

    lv_label_set_text(
        clean_label, "Clean Signal");

    lv_obj_set_style_text_color(
        clean_label, lv_color_hex(0xCBD5E1), 0);

    lv_obj_center(clean_label);

    // Whammy indicator
    lv_obj_t *whammy_row = lv_obj_create(play_screen);

    lv_obj_set_size(whammy_row, 200, 23);
    lv_obj_align(whammy_row, LV_ALIGN_TOP_MID, 0, 188);

    lv_obj_set_style_bg_color(
        whammy_row, lv_color_hex(0x293344), 0);

    lv_obj_set_style_border_width(whammy_row, 0, 0);
    lv_obj_set_style_radius(whammy_row, 5, 0);
    lv_obj_set_style_pad_all(whammy_row, 0, 0);
    lv_obj_set_scrollable(whammy_row, false);

    // Whammy assignment label
    whammy_label = lv_label_create(whammy_row);

    lv_label_set_text(whammy_label, "Whammy: Off");

    lv_obj_set_style_text_color(
        whammy_label, lv_color_hex(0x69717F), 0);

    lv_obj_align(
        whammy_label, LV_ALIGN_LEFT_MID, 10, 0);

    // Whammy status dot
    whammy_dot = lv_obj_create(whammy_row);

    lv_obj_set_size(whammy_dot, 10, 10);
    lv_obj_set_style_radius(whammy_dot, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_width(whammy_dot, 0, 0);
    lv_obj_set_style_bg_opa(whammy_dot, LV_OPA_COVER, 0);

    lv_obj_set_style_bg_color(
        whammy_dot, lv_color_hex(0x384153), 0);

    lv_obj_align(
        whammy_dot, LV_ALIGN_RIGHT_MID, -10, 0);

    lv_obj_set_scrollable(whammy_dot, false);

    // Encoder navigation group
    play_group = lv_group_create();
    lv_group_set_wrap(play_group, false);

    // Bypass button
    bypass_button = lv_button_create(play_screen);

    lv_obj_set_size(bypass_button, 200, 28);

    lv_obj_align(
        bypass_button,
        LV_ALIGN_BOTTOM_MID, 0, -35);

    lv_obj_set_style_bg_color(
        bypass_button,
        lv_color_hex(0x8582AB),
        LV_STATE_DEFAULT);

    lv_obj_set_style_bg_color(
        bypass_button,
        lv_color_hex(0xA858C4),
        LV_STATE_FOCUSED);

    bypass_label = lv_label_create(bypass_button);

    lv_label_set_text(
        bypass_label, "Bypass: OFF");

    lv_obj_set_style_text_color(
        bypass_label,
        lv_color_hex(0xFFFFFF), 0);

    lv_obj_center(bypass_label);

    lv_group_add_obj(play_group, bypass_button);

    // Back button
    back_button = lv_button_create(play_screen);

    lv_obj_set_size(back_button, 200, 25);

    lv_obj_align(
        back_button,
        LV_ALIGN_BOTTOM_MID, 0, -5);

    lv_obj_set_style_bg_color(
        back_button,
        lv_color_hex(0x8582AB),
        LV_STATE_DEFAULT);

    lv_obj_set_style_bg_color(
        back_button,
        lv_color_hex(0xA858C4),
        LV_STATE_FOCUSED);

    lv_obj_t *back_label =
        lv_label_create(back_button);

    lv_label_set_text(back_label, "Back");
    lv_obj_center(back_label);

    lv_group_add_obj(play_group, back_button);

    lv_group_focus_obj(bypass_button);
}


// Encoder rotation
void UI_Play_Scroll(MenuDirection_t direction)
{
    if (direction == MENU_DOWN)
        lv_group_focus_next(play_group);

    else if (direction == MENU_UP)
        lv_group_focus_prev(play_group);
}


// Encoder press
bool UI_Play_Enter(void)
{
    lv_obj_t *selected =
        lv_group_get_focused(play_group);

    if (selected == bypass_button)
    {
        if (active_preset_bank < 0)
        {
            // Manual mode: reversible bypass
            bypass_mode = !bypass_mode;
        }
        else
        {
            // Preset mode: clear current lever
            // without modifying saved presets
            Clear_Live_Effects();
        }

        UI_Play_Refresh();

        return false;
    }

    if (selected == back_button)
    {
        return true;
    }

    return false;
}


lv_obj_t *UI_Play_GetScreen(void)
{
    lv_group_focus_obj(bypass_button);

    return play_screen;
}
