/*
 * ui_presets.c
 *
 *  Created on: Dec 2, 2026
 *      Author: ewan
 *
 * Presets are organised in banks.  Each bank holds one preset per lever
 * position (3 levers x Up/Down = 6).  When a bank is switched on, the
 * physical levers load its presets.
 *
 *   Bank list  ->  Lever page (bank on/off + 6 slots)  ->  editor
 *                                                     ->  factory detail
 */
#include "ui_presets.h"
#include "ui_theme.h"
#include "ui_toast.h"
#include "pedal_type.h"
#include "factory_presets.h"
#include "ui_effects.h"

extern int8_t active_preset_bank;
extern int8_t active_preset_slot;
extern void Clear_Live_Effects(void);
extern void Clear_Preset_Bank(uint8_t bank);
extern void UI_MainMenu_Refresh(void);

extern Preset presets[NUM_PRESETS];
extern effect preset_whammy_targets[NUM_PRESETS];

static lv_obj_t *presets_screen = NULL;
static lv_obj_t *presets_title = NULL;
static lv_obj_t *presets_subtitle = NULL;
static lv_obj_t *presets_footer = NULL;
static lv_obj_t *presets_list = NULL;
static lv_group_t *presets_group = NULL;

// Lever page items: 0 = bank on/off, 1..6 = lever slots, then Back and
// (user banks only) Clear bank.
#define ITEM_BACK   (NUM_LEVER_INPUTS + 1)
#define ITEM_CLEAR  (NUM_LEVER_INPUTS + 2)

static lv_obj_t *preset_items[NUM_LEVER_INPUTS + 3];

_Static_assert(NUM_BANKS + 1 <= NUM_LEVER_INPUTS + 3,
               "preset_items[] too small for the bank list");

// Clear bank needs a second press to confirm
static bool clear_armed = false;

static uint8_t item_count = 0;
static uint8_t selected_bank = 0;

static bool selecting_lever = false;
static bool viewing_detail = false;   // factory preset detail page
static uint8_t last_lever_selection = 0;

static void UI_Presets_Clear(void)
{
    clear_armed = false;

    if (presets_group != NULL)
    {
        lv_group_delete(presets_group);
        presets_group = NULL;
    }

    lv_obj_clean(presets_list);
    lv_obj_scroll_to_y(presets_list, 0, LV_ANIM_OFF);

    presets_group = UI_Group_Create();
}

// Bank list and lever page fit on one screen (tighter rows and gaps, no
// scrolling); the factory detail page is taller and scrolls with the encoder.
// Both add up to at most UI_LIST_H (170) including the list's 8 px padding:
#define BANK_ROW_H   24     // 6 rows: 6*24 + 5*3 + 8 = 167
#define LEVER_ROW_H  30     // 5 rows: 5*30 + 4*3 + 8 = 170
#define FIXED_GAP    3

static void UI_Presets_SetScrollable(bool on)
{
    lv_obj_set_scrollable(presets_list, on);
    lv_obj_set_style_pad_row(presets_list, on ? UI_ROW_GAP : FIXED_GAP, 0);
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

static int UI_Presets_CountSet(uint8_t bank)
{
    int count = 0;

    for (int i = 0; i < NUM_LEVER_INPUTS; i++)
        if (UI_Presets_HasEffects(bank * NUM_LEVER_INPUTS + i))
            count++;

    return count;
}

static lv_obj_t *UI_Presets_BackRow(int index)
{
    lv_obj_t *row = UI_Row_Create(presets_list, presets_group,
                                  LV_SYMBOL_LEFT, "Back", NULL);

    preset_items[index] = row;

    return row;
}

/* ======================================================================
 * Bank list
 * ==================================================================== */

void UI_Presets_ShowBanks(void)
{
    selecting_lever = false;
    viewing_detail = false;
    item_count = NUM_BANKS + 1;

    UI_Presets_Clear();
    UI_Presets_SetScrollable(false);

    UI_Label_SetUpper(presets_title, "Presets");
    lv_label_set_text(presets_subtitle, "Each bank = 6 lever presets");
    lv_obj_set_style_text_color(presets_subtitle, lv_color_hex(UI_COL_TEXT_2), 0);
    lv_label_set_text(presets_footer, "Press: open   Hold: back");

    for (int i = 0; i < NUM_BANKS; i++)
    {
        bool factory = (i == FACTORY_BANK);
        bool active = (i == active_preset_bank);
        lv_obj_t *value = NULL;
        char name[16];

        if (factory)
            lv_snprintf(name, sizeof name, "Factory");
        else
            lv_snprintf(name, sizeof name, "Bank %d", i + 1);

        lv_obj_t *row = UI_Row_Create(
            presets_list, presets_group,
            factory ? LV_SYMBOL_SETTINGS : LV_SYMBOL_DIRECTORY,
            name, &value);

        preset_items[i] = row;
        lv_obj_set_height(row, BANK_ROW_H);   // 6 rows fit without scrolling

        if (active)
        {
            lv_obj_set_hidden(value, true);
            UI_Pill_Create(row, "ACTIVE", UI_COL_ON);
        }
        else
        {
            lv_label_set_text_fmt(value, "%d/%d set",
                                  UI_Presets_CountSet(i), NUM_LEVER_INPUTS);
            lv_obj_set_style_text_color(value, lv_color_hex(UI_COL_MUTED), 0);
        }
    }

    lv_obj_set_height(UI_Presets_BackRow(NUM_BANKS), BANK_ROW_H);

    lv_group_focus_obj(
        preset_items[active_preset_bank >= 0
                     ? active_preset_bank : 0]);
}

/* ======================================================================
 * Lever page
 *
 *   [ (o) Use this bank         [==O] ]
 *    1  [ ^ Up       * ] [ v Down   * ]
 *    2  [ ...                          ]
 *    3  [ ...                          ]
 *   [ <  Back                         ]
 * ==================================================================== */

// A full-width, transparent line holding buttons side by side
static lv_obj_t *UI_Presets_CreateLine(void)
{
    lv_obj_t *line = lv_obj_create(presets_list);

    lv_obj_remove_style_all(line);
    lv_obj_set_size(line, lv_pct(100), LEVER_ROW_H);
    lv_obj_set_flex_flow(line, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(line, LV_FLEX_ALIGN_START,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(line, 3, 0);
    lv_obj_set_scrollable(line, false);

    return line;
}

// Compact button that shares its line equally with its neighbours
static lv_obj_t *UI_Presets_CreateLineButton(lv_obj_t *line, int index,
                                             const char *icon, const char *text)
{
    lv_obj_t *button = UI_Row_Create(line, presets_group, icon, text, NULL);

    lv_obj_set_height(button, LEVER_ROW_H);
    lv_obj_set_flex_grow(button, 1);
    lv_obj_set_style_pad_left(button, 6, 0);
    lv_obj_set_style_pad_right(button, 6, 0);
    lv_obj_set_style_pad_column(button, 4, 0);
    lv_obj_set_width(UI_Row_Icon(button), LV_SIZE_CONTENT);
    lv_obj_set_hidden(lv_obj_get_child(button, 2), true);   // no value label

    preset_items[index] = button;

    return button;
}

// Clear bank button text: normal, or asking for the confirming press
static void UI_Presets_ShowClearArmed(bool armed)
{
    lv_obj_t *button = preset_items[ITEM_CLEAR];

    if (button == NULL)
        return;

    lv_obj_t *text = UI_Row_Text(button);

    lv_label_set_text(text, armed ? "Press again" : "Clear bank");

    if (armed)
        lv_obj_set_style_text_color(text, lv_color_hex(UI_COL_DANGER), 0);
    else
        lv_obj_remove_local_style_prop(text, LV_STYLE_TEXT_COLOR, 0);
}

static void UI_Presets_CreateLeverButton(
    lv_obj_t *parent,
    int index,
    uint8_t slot,
    const char *icon,
    const char *name,
    bool factory)
{
    lv_obj_t *button = UI_Row_Create(parent, presets_group, icon, name, NULL);

    // Both buttons share the line's remaining width equally
    lv_obj_set_height(button, LEVER_ROW_H);
    lv_obj_set_flex_grow(button, 1);
    lv_obj_set_style_pad_left(button, 4, 0);
    lv_obj_set_style_pad_right(button, 4, 0);
    lv_obj_set_style_pad_column(button, 3, 0);

    // Tight icon slot, and drop the unused value label (no flex gap)
    lv_obj_set_width(UI_Row_Icon(button), LV_SIZE_CONTENT);
    lv_obj_set_hidden(lv_obj_get_child(button, 2), true);

    // One line only: long names end in "..." instead of wrapping
    lv_obj_t *text = UI_Row_Text(button);
    const lv_font_t *font = factory ? UI_FONT_SMALL : UI_FONT_BODY;

    lv_obj_set_style_text_font(text, font, 0);
    lv_obj_set_height(text, lv_font_get_line_height(font));

    // Only a lever of the switched-on bank can be "playing"; a slot that is
    // merely being set up shows its set-up dot.
    if (slot == active_preset_slot && selected_bank == active_preset_bank)
    {
        // Playing right now
        lv_obj_t *play = UI_Label_Create(button, UI_FONT_SMALL, UI_COL_ON,
                                         LV_SYMBOL_PLAY);
        (void)play;
    }
    else
    {
        // Green = slot holds effects, grey = empty
        UI_Dot_Create(button, 8,
                      UI_Presets_HasEffects(slot) ? UI_COL_ON : UI_COL_RAISED);
    }

    // Register button for encoder navigation
    preset_items[index] = button;
}

static void UI_Presets_SetBankSubtitle(bool enabled)
{
    if (enabled)
    {
        lv_label_set_text(presets_subtitle, "ON - levers play this bank");
        lv_obj_set_style_text_color(presets_subtitle, lv_color_hex(UI_COL_ON), 0);
    }
    else
    {
        lv_label_set_text(presets_subtitle, "OFF - turn on to use levers");
        lv_obj_set_style_text_color(presets_subtitle, lv_color_hex(UI_COL_TEXT_2), 0);
    }
}

void UI_Presets_ShowLevers(void)
{
    bool factory = (selected_bank == FACTORY_BANK);

    selecting_lever = true;
    viewing_detail = false;
    item_count = factory ? ITEM_BACK + 1 : ITEM_CLEAR + 1;

    UI_Presets_Clear();
    UI_Presets_SetScrollable(false);
    bool enabled = (active_preset_bank == selected_bank);

    if (factory)
        UI_Label_SetUpper(presets_title, "Factory");
    else
        lv_label_set_text_fmt(presets_title, "BANK %d", selected_bank + 1);

    UI_Presets_SetBankSubtitle(enabled);

    lv_label_set_text(presets_footer,
                      factory ? "Press: view   Hold: back"
                              : "Press: edit   Hold: back");

    // Bank ON/OFF row
    lv_obj_t *toggle_value = NULL;
    lv_obj_t *toggle = UI_Row_Create(presets_list, presets_group,
                                     LV_SYMBOL_POWER, "Use this bank",
                                     &toggle_value);

    lv_obj_set_height(toggle, LEVER_ROW_H);
    lv_label_set_text(toggle_value, enabled ? "On" : "Off");
    lv_obj_set_style_text_color(toggle_value,
        lv_color_hex(enabled ? UI_COL_ON : UI_COL_MUTED), 0);

    lv_obj_t *sw = lv_switch_create(toggle);

    lv_obj_set_size(sw, 40, 22);
    lv_obj_set_clickable(sw, false);
    lv_obj_set_style_bg_color(sw, lv_color_hex(UI_COL_RAISED), LV_PART_MAIN);
    lv_obj_set_style_bg_color(sw, lv_color_hex(UI_COL_ON),
                              LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(sw, lv_color_white(), LV_PART_KNOB);
    lv_obj_set_state(sw, LV_STATE_CHECKED, enabled);

    preset_items[0] = toggle;

    // One line per physical lever: number + Up / Down slots
    for (int i = 0; i < 3; i++)
    {
        lv_obj_t *line = UI_Presets_CreateLine();

        lv_obj_t *number = UI_Label_Create(line, UI_FONT_MED, UI_COL_MUTED, "");

        lv_label_set_text_fmt(number, "%d", i + 1);
        lv_obj_set_width(number, 12);
        lv_obj_set_style_text_align(number, LV_TEXT_ALIGN_LEFT, 0);

        // Calculate saved preset slots
        uint8_t up_slot =
            selected_bank * NUM_LEVER_INPUTS
            + i * 2;

        uint8_t down_slot = up_slot + 1;

        // Factory bank buttons show the preset name instead of Up/Down.
        UI_Presets_CreateLeverButton(
            line, 1 + i * 2, up_slot,
            factory ? NULL : LV_SYMBOL_UP,
            factory ? factory_preset_name(i * 2) : "Up",
            factory);

        UI_Presets_CreateLeverButton(
            line, 2 + i * 2, down_slot,
            factory ? NULL : LV_SYMBOL_DOWN,
            factory ? factory_preset_name(i * 2 + 1) : "Down",
            factory);
    }

    if (factory)
    {
        // Read-only bank: nothing to clear
        lv_obj_set_height(UI_Presets_BackRow(ITEM_BACK), LEVER_ROW_H);
    }
    else
    {
        // [ < Back ][ Clear bank ] on one line, so the page still fits
        lv_obj_t *line = UI_Presets_CreateLine();

        UI_Presets_CreateLineButton(line, ITEM_BACK, LV_SYMBOL_LEFT, "Back");

        lv_obj_t *clear = UI_Presets_CreateLineButton(
            line, ITEM_CLEAR, LV_SYMBOL_TRASH, "Clear bank");

        lv_obj_set_style_text_color(UI_Row_Icon(clear),
                                    lv_color_hex(UI_COL_DANGER), 0);
    }

    lv_group_focus_obj(preset_items[last_lever_selection]);
}

/* ======================================================================
 * Factory preset detail (read only): effects in processing order with
 * their settings, plus the whammy assignment.
 * ==================================================================== */

static void UI_Presets_ShowDetail(uint8_t slot)
{
    viewing_detail = true;
    item_count = 1;                       // only the Back button

    UI_Presets_Clear();
    UI_Presets_SetScrollable(true);

    UI_Label_SetUpper(
        presets_title, factory_preset_name(slot % NUM_LEVER_INPUTS));
    lv_label_set_text(presets_subtitle, "Factory preset - read only");
    lv_obj_set_style_text_color(presets_subtitle, lv_color_hex(UI_COL_TEXT_2), 0);
    lv_label_set_text(presets_footer, "Turn: scroll   Press: back");

    const Preset *preset = &presets[slot];
    int order = 0;

    for (int i = 0; preset->chain != NULL && i < preset->length; i++)
    {
        const effect_pair *fx = &preset->chain[i];

        if (!fx->effect_params.enable ||
            fx->effect_type == E_BYPASS ||
            fx->effect_params.settings == NULL)
        {
            continue;
        }

        uint8_t count = UI_Effects_ParamCount(fx->effect_type);

        lv_obj_t *card = UI_Card_Create(presets_list);

        lv_obj_set_width(card, lv_pct(100));
        lv_obj_set_height(card, LV_SIZE_CONTENT);
        lv_obj_set_style_pad_all(card, 8, 0);
        lv_obj_set_style_pad_left(card, 12, 0);
        lv_obj_set_style_border_side(card, LV_BORDER_SIDE_LEFT, 0);
        lv_obj_set_style_border_width(card, 5, 0);
        lv_obj_set_style_border_color(card, UI_EffectColor(fx->effect_type), 0);
        lv_obj_set_flex_flow(card, LV_FLEX_FLOW_ROW_WRAP);
        lv_obj_set_style_pad_row(card, 3, 0);

        // "1  Distortion"
        lv_obj_t *name = UI_Label_Create(card, UI_FONT_BODY,
                                         UI_EffectColorHex(fx->effect_type), "");

        lv_label_set_text_fmt(name, "%d  %s", ++order,
                              UI_Effects_Name(fx->effect_type));
        lv_obj_set_width(name, lv_pct(100));

        // Settings, two per line: "Gain  12 dB"
        for (uint8_t k = 0; k < count; k++)
        {
            char value[24];

            UI_Effects_FormatValue(fx->effect_type, k,
                                   fx->effect_params.settings[k],
                                   value, sizeof value);

            lv_obj_t *item = UI_Label_Create(card, UI_FONT_SMALL, UI_COL_TEXT_2, "");

            lv_label_set_recolor(item, true);
            lv_label_set_text_fmt(item, "%s #F1F5F9 %s#",
                                  UI_Effects_ParamName(fx->effect_type, k), value);
            lv_obj_set_width(item, lv_pct(50));
        }
    }

    if (order == 0)
    {
        lv_obj_t *clean = UI_Label_Create(presets_list, UI_FONT_MED, UI_COL_TEXT_2,
                                          LV_SYMBOL_AUDIO "  Clean signal");
        lv_obj_set_width(clean, lv_pct(100));
        lv_obj_set_style_text_align(clean, LV_TEXT_ALIGN_CENTER, 0);
    }

    // Whammy assignment
    effect target = preset_whammy_targets[slot];

    lv_obj_t *whammy = UI_Label_Create(presets_list, UI_FONT_SMALL, UI_COL_TEXT_2, "");

    lv_label_set_recolor(whammy, true);

    if (target == E_BYPASS)
        lv_label_set_text(whammy, LV_SYMBOL_CHARGE " Whammy bar  #64748B off#");
    else
        lv_label_set_text_fmt(whammy, LV_SYMBOL_CHARGE " Whammy bar  #%06lX %s#",
                              (unsigned long)UI_EffectColorHex(target),
                              UI_Effects_Name(target));

    lv_obj_set_width(whammy, lv_pct(100));
    lv_obj_set_style_text_align(whammy, LV_TEXT_ALIGN_CENTER, 0);

    UI_Presets_BackRow(0);

    lv_group_focus_obj(preset_items[0]);
    lv_obj_scroll_to_y(presets_list, 0, LV_ANIM_OFF);
}

void UI_Presets_Init(void)
{
    presets_screen = UI_Screen_Create("Presets", &presets_title, &presets_subtitle);
    presets_footer = UI_Footer_Create(presets_screen, "");
    presets_list = UI_List_Create(presets_screen, UI_LIST_Y, UI_LIST_H);

    UI_Presets_ShowBanks();
}

void UI_Presets_Scroll(MenuDirection_t direction)
{
    // Detail page: the only focusable item is Back, so turning scrolls
    // the cards instead of moving focus.
    if (viewing_detail)
    {
        lv_obj_scroll_by_bounded(presets_list, 0,
                                 direction == MENU_DOWN ? -40 : 40,
                                 LV_ANIM_ON);
        return;
    }

    // Turning away cancels a pending Clear bank
    if (clear_armed)
    {
        clear_armed = false;
        UI_Presets_ShowClearArmed(false);
    }

    UI_Group_Step(presets_group, direction == MENU_DOWN);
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

    // Factory preset detail page: only a Back button
    if (viewing_detail)
    {
        UI_Presets_ShowLevers();

        return PRESET_STAY;
    }

    // Bank selection page
    if (!selecting_lever)
    {
        if (selected == NUM_BANKS)
            return PRESET_EXIT;

        selected_bank = selected;
        last_lever_selection = 0;

        UI_Presets_ShowLevers();

        return PRESET_STAY;
    }

    // Toggle preset bank ON/OFF
    if (selected == 0)
    {
        if (active_preset_bank == selected_bank)
        {
            // Disable preset bank: back to the manual sound as it was
            active_preset_bank = -1;
            UI_Effects_RestoreManual();

            UI_Toast_Show(LV_SYMBOL_POWER, "Bank off - manual mode", UI_COL_MUTED);
        }
        else
        {
            // Enable preset bank (the manual sound is kept aside first)
            UI_Effects_StashManual();
            Clear_Live_Effects();
            active_preset_bank = selected_bank;

            if (selected_bank == FACTORY_BANK)
                UI_Toast_Show(LV_SYMBOL_OK, "Factory bank on", UI_COL_ON);
            else
            {
                char text[24];
                lv_snprintf(text, sizeof text, "Bank %d on", selected_bank + 1);
                UI_Toast_Show(LV_SYMBOL_OK, text, UI_COL_ON);
            }
        }

        last_lever_selection = 0;
        UI_Presets_ShowLevers();

        return PRESET_STAY;
    }
    // Back button
    if (selected == ITEM_BACK)
    {
        UI_Presets_ShowBanks();

        return PRESET_STAY;
    }

    // Clear bank: first press asks, second press clears
    if (selected == ITEM_CLEAR)
    {
        char text[32];

        if (!clear_armed)
        {
            clear_armed = true;
            UI_Presets_ShowClearArmed(true);

            lv_snprintf(text, sizeof text, "Press again to clear Bank %d",
                        selected_bank + 1);
            UI_Toast_Show(LV_SYMBOL_WARNING, text, UI_COL_DANGER);

            return PRESET_STAY;
        }

        Clear_Preset_Bank(selected_bank);
        UI_MainMenu_Refresh();          // the playing sound may have stopped

        lv_snprintf(text, sizeof text, "Bank %d cleared", selected_bank + 1);
        UI_Toast_Show(LV_SYMBOL_TRASH, text, UI_COL_MUTED);

        last_lever_selection = ITEM_BACK;
        UI_Presets_ShowLevers();        // also disarms

        return PRESET_STAY;
    }

    // Remember selected lever direction
    last_lever_selection = selected;

    uint8_t slot = selected_bank * NUM_LEVER_INPUTS
                   + (selected - 1);

    // Factory presets are not editable: show their chain and settings.
    // (Only the bank ON/OFF row changes what is playing.)
    if (selected_bank == FACTORY_BANK)
    {
        UI_Presets_ShowDetail(slot);

        return PRESET_STAY;
    }

    // Return selected preset slot (opens the editor)
    return slot;
}

int UI_Presets_Back(void)
{
    if (viewing_detail)
    {
        UI_Presets_ShowLevers();
        return PRESET_STAY;
    }

    if (selecting_lever)
    {
        UI_Presets_ShowBanks();
        return PRESET_STAY;
    }

    return PRESET_EXIT;
}

lv_obj_t *UI_Presets_GetScreen(void)
{
    return presets_screen;
}
