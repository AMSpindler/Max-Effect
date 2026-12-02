/*
 * ui_presets.c
 *
 *  Created on: Dec 2, 2026
 *      Author: ewan
 */
#include "ui_presets.h"
#include "pedal_type.h"

extern int8_t active_preset_bank;

static lv_obj_t *presets_screen = NULL;
static lv_group_t *presets_group = NULL;

static lv_obj_t *preset_items[NUM_LEVER_INPUTS + 2];

static uint8_t item_count = 0;
static uint8_t selected_bank = 0;

static bool selecting_lever = false;

static const char *lever_names[] = {
    "Lever 1 Up",
    "Lever 1 Down",
    "Lever 2 Up",
    "Lever 2 Down",
    "Lever 3 Up",
    "Lever 3 Down",
    "Back"
};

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

void UI_Presets_ShowLevers(void)
{
    selecting_lever = true;
    item_count = NUM_LEVER_INPUTS + 2;

    UI_Presets_Clear();

    lv_obj_t *title = lv_label_create(presets_screen);

    lv_label_set_text_fmt(
        title, "Preset %d", selected_bank + 1);

    lv_obj_set_style_text_color(
        title, lv_color_hex(0xFFFFFF), 0);

    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);

    for (int i = 0; i < item_count; i++)
    {
        lv_obj_t *label = UI_Presets_CreateButton(
            i, 35 + i * 29, 25);

        if (i == 0)
        {
            bool enabled =
                (active_preset_bank == selected_bank);

            lv_label_set_text(
                label,
                enabled ? "Preset: ON" : "Preset: OFF");

            lv_obj_set_style_text_color(
                label,
                lv_color_hex(enabled ?
                             0x4ADE80 : 0xFFFFFF),
                0);
        }
        else
        {
            lv_label_set_text(
                label, lever_names[i - 1]);
        }
    }

    lv_group_focus_obj(preset_items[0]);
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
            // Turn this preset OFF
            active_preset_bank = -1;
        }
        else
        {
            // Activate this preset,
            // replacing any previous active bank
            active_preset_bank = selected_bank;
        }

        UI_Presets_ShowLevers();

        return PRESET_STAY;
    }

    // Back button
    if (selected == NUM_LEVER_INPUTS + 1)
    {
        UI_Presets_ShowBanks();

        return PRESET_STAY;
    }

    // Return selected preset slot
    return selected_bank * NUM_LEVER_INPUTS
           + (selected - 1);
}

lv_obj_t *UI_Presets_GetScreen(void)
{
    return presets_screen;
}

