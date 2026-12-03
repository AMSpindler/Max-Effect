/*
 * ui_presets.c
 *
 *  Created on: Dec 2, 2026
 *      Author: ewan
 */
#include "ui_presets.h"
#include "pedal_type.h"

extern int8_t active_preset_bank;
extern void Clear_Live_Effects(void);

extern Preset presets[NUM_PRESETS];

static lv_obj_t *presets_screen = NULL;
static lv_group_t *presets_group = NULL;

static lv_obj_t *preset_items[NUM_LEVER_INPUTS + 2];

static uint8_t item_count = 0;
static uint8_t selected_bank = 0;

static bool selecting_lever = false;
static uint8_t last_lever_selection = 0;

static void UI_Presets_Clear(void)
{
    if (presets_group != NULL)
    {
        lv_group_delete(presets_group);
        presets_group = NULL;
    }

    lv_obj_clean(presets_screen);

    presets_group = lv_group_create();
    lv_group_set_wrap(presets_group, false);
}

static lv_obj_t *UI_Presets_CreateButton(
    int index, int y, int height)
{
    lv_obj_t *button = lv_button_create(presets_screen);

    lv_obj_set_size(button, 210, height);

    lv_obj_align(
        button, LV_ALIGN_TOP_MID, 0, y);

    lv_obj_set_style_bg_color(
        button,
        lv_color_hex(0x8582AB),
        LV_STATE_DEFAULT);

    lv_obj_set_style_bg_color(
        button,
        lv_color_hex(0xA858C4),
        LV_STATE_FOCUSED);

    preset_items[index] = button;

    lv_group_add_obj(presets_group, button);

    lv_obj_t *label = lv_label_create(button);
    lv_obj_center(label);

    return label;
}

void UI_Presets_ShowBanks(void)
{
    selecting_lever = false;
    item_count = NUM_PRESET_BANKS + 1;

    UI_Presets_Clear();

    lv_obj_t *title = lv_label_create(presets_screen);

    lv_label_set_text(title, "Presets");

    lv_obj_set_style_text_color(
        title, lv_color_hex(0xFFFFFF), 0);

    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);

    for (int i = 0; i < item_count; i++)
    {
        lv_obj_t *label = UI_Presets_CreateButton(
            i, 40 + i * 45, 38);

        if (i == NUM_PRESET_BANKS)
        {
            lv_label_set_text(label, "Back");
        }
        else
        {
            lv_label_set_text_fmt(
                label,
                "Preset %d%s",
                i + 1,
                i == active_preset_bank ? " (Active)" : ""
            );
        }
    }

    lv_group_focus_obj(
        preset_items[active_preset_bank >= 0
                     ? active_preset_bank : 0]);
}

// Check whether a preset slot has any enabled effects
static bool UI_Presets_HasEffects(uint8_t slot)
{
    if (slot >= NUM_PRESETS)
        return false;

    Preset *preset = &presets[slot];

    if (preset->chain == NULL)
        return false;

    for (int i = 0; i < preset->length; i++)
    {
        if (preset->chain[i].effect_params.enable &&
            preset->chain[i].effect_type != E_BYPASS)
        {
            return true;
        }
    }

    return false;
}

static void UI_Presets_CreateLeverButton(
    lv_obj_t *parent,
    int index,
    int x,
    const char *name,
    uint8_t slot)
{
    // Create direction button
    lv_obj_t *button = lv_button_create(parent);

    lv_obj_set_size(button, 96, 27);

    lv_obj_align(
        button, LV_ALIGN_TOP_LEFT, x, 21);

    lv_obj_set_style_bg_color(
        button,
        lv_color_hex(0x8582AB),
        LV_STATE_DEFAULT);

    lv_obj_set_style_bg_color(
        button,
        lv_color_hex(0xA858C4),
        LV_STATE_FOCUSED);

    lv_obj_set_style_radius(button, 4, 0);
    lv_obj_set_style_pad_all(button, 0, 0);

    // Register button for encoder navigation
    preset_items[index] = button;

    lv_group_add_obj(presets_group, button);

    // Up/Down label
    lv_obj_t *label = lv_label_create(button);

    lv_label_set_text(label, name);

    lv_obj_set_style_text_color(
        label, lv_color_hex(0xFFFFFF), 0);

    lv_obj_align(
        label, LV_ALIGN_CENTER, -7, 0);

    // Saved-effect indicator
    lv_obj_t *indicator = lv_obj_create(button);

    lv_obj_set_size(indicator, 10, 10);

    lv_obj_set_style_radius(
        indicator, LV_RADIUS_CIRCLE, 0);

    lv_obj_set_style_border_width(
        indicator, 0, 0);

    lv_obj_set_style_pad_all(
        indicator, 0, 0);

    lv_obj_set_style_bg_opa(
        indicator, LV_OPA_COVER, 0);

    bool has_effects =
        UI_Presets_HasEffects(slot);

    lv_obj_set_style_bg_color(
        indicator,
        lv_color_hex(
            has_effects ? 0x4ADE80 : 0x384153),
        0);

    lv_obj_align(
        indicator, LV_ALIGN_RIGHT_MID, -7, 0);

    lv_obj_set_scrollable(indicator, false);
    lv_obj_set_clickable(indicator, false);
}

void UI_Presets_ShowLevers(void)
{
    selecting_lever = true;
    item_count = NUM_LEVER_INPUTS + 2;

    UI_Presets_Clear();

    // Screen title
    lv_obj_t *title = lv_label_create(presets_screen);

    lv_label_set_text_fmt(
        title, "Preset %d", selected_bank + 1);

    lv_obj_set_style_text_color(
        title, lv_color_hex(0xFFFFFF), 0);

    lv_obj_align(
        title, LV_ALIGN_TOP_MID, 0, 10);


    // Preset ON/OFF button
    lv_obj_t *toggle_label =
        UI_Presets_CreateButton(0, 35, 27);

    bool enabled =
        (active_preset_bank == selected_bank);

    lv_label_set_text(
        toggle_label,
        enabled ? "Preset: ON" : "Preset: OFF");

    lv_obj_set_style_text_color(
        toggle_label,
        lv_color_hex(
            enabled ? 0x4ADE80 : 0xFFFFFF),
        0);


    // Create three physical lever cards
    for (int i = 0; i < 3; i++)
    {
        lv_obj_t *card = lv_obj_create(presets_screen);

        lv_obj_set_size(card, 210, 54);

        lv_obj_align(
            card,
            LV_ALIGN_TOP_MID,
            0, 70 + i * 59);

        lv_obj_set_style_bg_color(
            card, lv_color_hex(0x293344), 0);

        lv_obj_set_style_radius(card, 6, 0);

        lv_obj_set_style_border_width(card, 0, 0);

        lv_obj_set_style_pad_all(card, 0, 0);

        lv_obj_set_scrollable(card, false);
        lv_obj_set_clickable(card, false);


        // Lever title
        lv_obj_t *lever_title =
            lv_label_create(card);

        lv_label_set_text_fmt(
            lever_title, "Lever %d", i + 1);

        lv_obj_set_style_text_color(
            lever_title,
            lv_color_hex(0xCBD5E1),
            0);

        lv_obj_align(
            lever_title,
            LV_ALIGN_TOP_MID, 0, 2);


        // Calculate saved preset slots
        uint8_t up_slot =
            selected_bank * NUM_LEVER_INPUTS
            + i * 2;

        uint8_t down_slot = up_slot + 1;


        // Up button
        UI_Presets_CreateLeverButton(
            card,
            1 + i * 2,
            7,
            "Up",
            up_slot);


        // Down button
        UI_Presets_CreateLeverButton(
            card,
            2 + i * 2,
            107,
            "Down",
            down_slot);
    }


    // Back button
    lv_obj_t *back_label =
        UI_Presets_CreateButton(
            NUM_LEVER_INPUTS + 1,
            250,
            25);

    lv_label_set_text(back_label, "Back");

    lv_group_focus_obj(preset_items[last_lever_selection]);
}

void UI_Presets_Init(void)
{
    presets_screen = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        presets_screen,
        lv_color_hex(0x151D29),
        0);

    lv_obj_set_scrollable(presets_screen, false);

    UI_Presets_ShowBanks();
}

void UI_Presets_Scroll(MenuDirection_t direction)
{
    if (presets_group == NULL)
        return;

    if (direction == MENU_DOWN)
        lv_group_focus_next(presets_group);

    else if (direction == MENU_UP)
        lv_group_focus_prev(presets_group);
}

int UI_Presets_Enter(void)
{
    lv_obj_t *focused =
        lv_group_get_focused(presets_group);

    int selected = -1;

    for (int i = 0; i < item_count; i++)
    {
        if (focused == preset_items[i])
        {
            selected = i;
            break;
        }
    }

    if (selected < 0)
        return PRESET_STAY;

    // Bank selection page
    if (!selecting_lever)
    {
        if (selected == NUM_PRESET_BANKS)
            return PRESET_EXIT;

        selected_bank = selected;

        UI_Presets_ShowLevers();

        return PRESET_STAY;
    }

    // Toggle preset bank ON/OFF
    if (selected == 0)
    {
        if (active_preset_bank == selected_bank)
        {
            // Disable preset bank
            active_preset_bank = -1;
        }
        else
        {
            // Enable preset bank
            active_preset_bank = selected_bank;
        }

        // Clear currently playing effects
        Clear_Live_Effects();

        UI_Presets_ShowLevers();

        return PRESET_STAY;
    }
    // Back button
    if (selected == NUM_LEVER_INPUTS + 1)
    {
        UI_Presets_ShowBanks();

        return PRESET_STAY;
    }

    // Remember selected lever direction
    last_lever_selection = selected;

    // Return selected preset slot
    return selected_bank * NUM_LEVER_INPUTS
           + (selected - 1);
}

lv_obj_t *UI_Presets_GetScreen(void)
{
    return presets_screen;
}

