/*
 * ui_play.c
 *
 *  Created on: Dec 2, 2026
 *      Author: ewan
 *
 * Performance view - readable at a glance while playing:
 *
 *                 BANK 2                    <- mode line (accent)
 *   ( ========  LEVER 1 UP  ======== )      <- hero card, glowing gradient
 *   (1) Distortion ~~~  (4) Reverb ~~~      <- chain in processing order,
 *   (2) Delay      ~~~  (5) Wah    ~~~         two columns (landscape),
 *   (3) Pitch      ~~~                         tinted in each effect's color
 *   Whammy  Wah
 *   [=========-------------------------]    <- live bar position
 *   [      Bypass      ] [  < Back  ]
 *
 * Bypass is the guaranteed way to a clean signal in every mode:
 *   manual mode : toggles bypass_mode (reversible, shown as BYPASSED)
 *   bank active : clears the live chain until the next lever press
 */
#include "ui_play.h"
#include "ui_theme.h"
#include "pedal_type.h"
#include "main.h"
#include "whammy.h"
#include "factory_presets.h"

extern uint8_t chain_length;
extern effect_pair effect_chain[NUM_EFFECTS];

extern int8_t active_preset_bank;
extern int8_t active_preset_slot;
extern volatile bool bypass_mode;

extern void Clear_Live_Effects(void);

#define PLAY_MAX_EFFECTS 5
#define HERO_Y           28
#define HERO_H           38
#define CHAIN_Y          (HERO_Y + HERO_H + 8)
#define CHAIN_ROW_H      22
#define CHAIN_ROW_GAP    3
#define CHAIN_ROWS       3      /* per column: effects 1-3 left, 4-5 right */
#define CHAIN_COL_GAP    6
#define CHAIN_COL_W      ((UI_CONTENT_W - CHAIN_COL_GAP) / 2)
#define CHAIN_H          (CHAIN_ROWS * CHAIN_ROW_H + (CHAIN_ROWS - 1) * CHAIN_ROW_GAP)
#define WHAMMY_Y         (CHAIN_Y + CHAIN_H + 6)
#define BUTTONS_Y        (WHAMMY_Y + 34)
#define BUTTONS_H        34
#define BACK_W           88
#define BYPASS_W         (UI_CONTENT_W - BACK_W - 8)

static lv_obj_t *play_screen = NULL;
static lv_group_t *play_group = NULL;

static lv_obj_t *mode_label;
static lv_obj_t *name_label;

static lv_obj_t *effect_rows[PLAY_MAX_EFFECTS];
static lv_obj_t *effect_badges[PLAY_MAX_EFFECTS];
static lv_obj_t *effect_numbers[PLAY_MAX_EFFECTS];
static lv_obj_t *effect_labels[PLAY_MAX_EFFECTS];

static lv_obj_t *clean_label;
static lv_obj_t *clean_hint;
static lv_obj_t *bypass_banner;

static lv_obj_t *whammy_label;
static lv_obj_t *whammy_bar;

static lv_obj_t *bypass_button;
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

static const char *UI_Play_Dir(int lever)
{
    return lever % 2 == 0 ? LV_SYMBOL_UP : LV_SYMBOL_DOWN;
}

// Mode line + hero name
static void UI_Play_RefreshTitle(void)
{
    char name[40];

    if (active_preset_bank == FACTORY_BANK)
        lv_label_set_text(mode_label, "FACTORY");
    else if (active_preset_bank >= 0)
        lv_label_set_text_fmt(mode_label, "BANK %d", active_preset_bank + 1);
    else
        lv_label_set_text(mode_label, "MANUAL");

    if (active_preset_slot >= 0)
    {
        int bank = active_preset_slot / NUM_LEVER_INPUTS;
        int lever = active_preset_slot % NUM_LEVER_INPUTS;

        if (bank == FACTORY_BANK)
        {
            // Factory presets are shown by name
            lv_snprintf(name, sizeof name, "%s", factory_preset_name(lever));
        }
        else
        {
            if (bank != active_preset_bank)
                lv_label_set_text_fmt(mode_label, "PREVIEW  BANK %d", bank + 1);

            lv_snprintf(name, sizeof name, "Lever %d %s",
                        lever / 2 + 1, UI_Play_Dir(lever));
        }
    }
    else if (active_preset_bank >= 0)
    {
        lv_snprintf(name, sizeof name, "Pick a lever");
    }
    else
    {
        lv_snprintf(name, sizeof name, "Live effects");
    }

    UI_Label_SetUpper(name_label, name);
}

// Refresh the currently playing chain
void UI_Play_Refresh(void)
{
    if (play_screen == NULL)
        return;

    if (lv_screen_active() != play_screen)
        return;

    UI_Play_RefreshTitle();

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

        // Muted colors while bypassed (no opacity layers: cheaper to draw)
        uint32_t color = bypass_mode ? UI_COL_MUTED : UI_EffectColorHex(e);

        lv_label_set_text_fmt(effect_numbers[row], "%d", row + 1);
        lv_label_set_text(effect_labels[row], UI_Play_EffectName(e));

        lv_obj_set_style_bg_color(effect_rows[row], UI_Tint(color, 95), 0);
        lv_obj_set_style_bg_color(effect_badges[row], lv_color_hex(color), 0);
        lv_obj_set_style_text_color(effect_labels[row],
            lv_color_hex(bypass_mode ? UI_COL_MUTED : UI_COL_TEXT), 0);

        lv_obj_set_hidden(effect_rows[row], false);

        row++;
    }

    // Hide unused rows
    for (int i = row; i < PLAY_MAX_EFFECTS; i++)
        lv_obj_set_hidden(effect_rows[i], true);

    // Clean signal message if no effects
    lv_obj_set_hidden(clean_label, row != 0);

    // In bank mode an empty chain comes from Bypass: say how to get back
    lv_obj_set_hidden(clean_hint, !(row == 0 && active_preset_bank >= 0));

    lv_obj_set_hidden(bypass_banner, !(bypass_mode && row != 0));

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
    bool whammy_active = target_enabled && !bypass_mode;
    uint32_t whammy_color = whammy_active ? UI_EffectColorHex(target) : UI_COL_MUTED;

    if (target == E_BYPASS || target_name[0] == '\0')
        lv_label_set_text(whammy_label, LV_SYMBOL_CHARGE " Whammy  #64748B off#");
    else
        lv_label_set_text_fmt(whammy_label, LV_SYMBOL_CHARGE " Whammy  #%06lX %s#",
                              (unsigned long)whammy_color, target_name);

    UI_Bar_SetColor(whammy_bar, whammy_color);

    // Bypass button glows amber while manual bypass is on
    bool lit = bypass_mode && active_preset_bank < 0;

    lv_obj_set_style_bg_color(bypass_button,
        lit ? UI_Tint(UI_COL_WARN, 110) : lv_color_hex(UI_COL_SURFACE), 0);
    lv_obj_set_style_bg_grad_color(bypass_button,
        lit ? UI_Tint(UI_COL_WARN, 40) : lv_color_hex(UI_COL_SURFACE), 0);
    lv_obj_set_style_bg_color(bypass_button,
        lit ? UI_Tint(UI_COL_WARN, 170) : UI_Tint(UI_COL_ACCENT, 110),
        LV_STATE_FOCUSED);
    lv_obj_set_style_border_color(bypass_button,
        lv_color_hex(lit ? UI_COL_WARN : UI_COL_ACCENT), 0);
    lv_obj_set_style_shadow_color(bypass_button,
        lv_color_hex(lit ? UI_COL_WARN : UI_COL_ACCENT), 0);
}

// Live whammy bar position
static void UI_Play_Tick(lv_timer_t *timer)
{
    (void)timer;

    if (play_screen == NULL || lv_screen_active() != play_screen)
        return;

    lv_bar_set_value(whammy_bar,
                     (int32_t)(whammy_position() * 1000.0f), LV_ANIM_OFF);
}

static lv_obj_t *UI_Play_CreateButton(lv_obj_t *parent, const char *icon,
                                      const char *text, int32_t width)
{
    lv_obj_t *button = UI_Row_Create(parent, play_group, icon, text, NULL);

    lv_obj_set_size(button, width, BUTTONS_H);
    lv_obj_set_flex_align(button, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    // Text must not grow, so the content stays centered
    lv_obj_t *label = UI_Row_Text(button);
    lv_obj_set_flex_grow(label, 0);
    lv_obj_set_width(label, LV_SIZE_CONTENT);

    return button;
}

static lv_obj_t *UI_Play_Plain(lv_obj_t *parent)
{
    lv_obj_t *o = lv_obj_create(parent);

    lv_obj_remove_style_all(o);
    lv_obj_set_scrollable(o, false);
    lv_obj_set_clickable(o, false);

    return o;
}

// Initialize performance screen
void UI_Play_Init(void)
{
    play_screen = UI_Screen_Create("", NULL, NULL);

    // Mode line
    mode_label = UI_Label_Create(play_screen, UI_FONT_SMALL, UI_COL_ACCENT, "");
    lv_obj_set_width(mode_label, 150);
    lv_obj_set_style_text_align(mode_label, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_long_mode(mode_label, LV_LABEL_LONG_MODE_DOTS);
    lv_obj_set_style_text_letter_space(mode_label, 2, 0);
    lv_obj_align(mode_label, LV_ALIGN_TOP_MID, 0, 7);

    // Hero card with the preset / lever name
    lv_obj_t *hero = UI_Card_Create(play_screen);

    lv_obj_set_size(hero, UI_CONTENT_W, HERO_H);
    lv_obj_set_pos(hero, UI_SIDE_PAD, HERO_Y);
    lv_obj_set_style_pad_all(hero, 0, 0);
    lv_obj_set_style_bg_color(hero, UI_Tint(UI_COL_ACCENT, 120), 0);
    lv_obj_set_style_bg_grad_color(hero, lv_color_hex(UI_COL_SURFACE), 0);
    lv_obj_set_style_bg_grad_dir(hero, LV_GRAD_DIR_HOR, 0);
    lv_obj_set_style_border_color(hero, UI_Tint(UI_COL_ACCENT, 160), 0);

    name_label = UI_Label_Create(hero, UI_FONT_BIG, UI_COL_TEXT, "");
    lv_obj_set_width(name_label, UI_CONTENT_W - 16);
    lv_obj_set_style_text_align(name_label, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_letter_space(name_label, 2, 0);
    lv_label_set_long_mode(name_label, LV_LABEL_LONG_MODE_DOTS);
    lv_obj_center(name_label);

    // Chain rows: tinted gradient + round number badge in the effect color
    for (int i = 0; i < PLAY_MAX_EFFECTS; i++)
    {
        lv_obj_t *row = UI_Play_Plain(play_screen);

        effect_rows[i] = row;

        int col = i / CHAIN_ROWS;
        int line = i % CHAIN_ROWS;

        lv_obj_set_size(row, CHAIN_COL_W, CHAIN_ROW_H);
        lv_obj_set_pos(row, UI_SIDE_PAD + col * (CHAIN_COL_W + CHAIN_COL_GAP),
                       CHAIN_Y + line * (CHAIN_ROW_H + CHAIN_ROW_GAP));
        lv_obj_set_style_radius(row, CHAIN_ROW_H / 2, 0);
        lv_obj_set_style_bg_opa(row, LV_OPA_COVER, 0);
        lv_obj_set_style_bg_grad_color(row, lv_color_hex(UI_COL_BG), 0);
        lv_obj_set_style_bg_grad_dir(row, LV_GRAD_DIR_HOR, 0);

        effect_badges[i] = UI_Play_Plain(row);
        lv_obj_set_size(effect_badges[i], 16, 16);
        lv_obj_set_style_radius(effect_badges[i], LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_opa(effect_badges[i], LV_OPA_COVER, 0);
        lv_obj_align(effect_badges[i], LV_ALIGN_LEFT_MID, 2, 0);

        effect_numbers[i] = UI_Label_Create(effect_badges[i], UI_FONT_SMALL, UI_COL_BG, "");
        lv_obj_center(effect_numbers[i]);

        effect_labels[i] = UI_Label_Create(row, UI_FONT_BODY, UI_COL_TEXT, "");
        lv_obj_align(effect_labels[i], LV_ALIGN_LEFT_MID, 26, 0);

        lv_obj_set_hidden(row, true);
    }

    // Empty chain
    clean_label = UI_Label_Create(play_screen, UI_FONT_MED, UI_COL_TEXT_2,
                                  LV_SYMBOL_AUDIO "  Clean signal");
    lv_obj_align(clean_label, LV_ALIGN_TOP_MID, 0, CHAIN_Y + CHAIN_H / 2 - 20);

    clean_hint = UI_Label_Create(play_screen, UI_FONT_SMALL, UI_COL_MUTED,
                                 "Press a lever to restore");
    lv_obj_align(clean_hint, LV_ALIGN_TOP_MID, 0, CHAIN_Y + CHAIN_H / 2 + 4);

    // Bypass banner over the (dimmed) chain
    bypass_banner = UI_Pill_Create(play_screen, LV_SYMBOL_MUTE "  BYPASSED", UI_COL_WARN);
    lv_obj_set_style_text_letter_space(bypass_banner, 2, 0);
    lv_obj_set_style_pad_hor(bypass_banner, 18, 0);
    lv_obj_set_style_pad_ver(bypass_banner, 7, 0);
    lv_obj_set_style_border_width(bypass_banner, 2, 0);
    lv_obj_set_style_border_color(bypass_banner, lv_color_hex(UI_COL_WARN), 0);
    lv_obj_set_style_shadow_width(bypass_banner, 16, 0);
    lv_obj_set_style_shadow_color(bypass_banner, lv_color_hex(UI_COL_WARN), 0);
    lv_obj_set_style_shadow_opa(bypass_banner, LV_OPA_40, 0);
    lv_obj_align(bypass_banner, LV_ALIGN_TOP_MID, 0, CHAIN_Y + CHAIN_H / 2 - 16);
    lv_obj_set_hidden(bypass_banner, true);

    // Whammy assignment + live bar position
    whammy_label = UI_Label_Create(play_screen, UI_FONT_SMALL, UI_COL_TEXT_2, "");
    lv_label_set_recolor(whammy_label, true);
    lv_obj_set_pos(whammy_label, UI_SIDE_PAD + 2, WHAMMY_Y);

    whammy_bar = UI_Bar_Create(play_screen, UI_CONTENT_W, 6, UI_COL_MUTED);
    lv_obj_set_pos(whammy_bar, UI_SIDE_PAD, WHAMMY_Y + 20);

    // Buttons
    play_group = UI_Group_Create();

    lv_obj_t *buttons = UI_Play_Plain(play_screen);

    // Extra room around the buttons for the focus glow
    lv_obj_set_size(buttons, UI_CONTENT_W + 8, BUTTONS_H + 8);
    lv_obj_set_pos(buttons, UI_SIDE_PAD - 4, BUTTONS_Y - 4);
    lv_obj_set_style_pad_all(buttons, 4, 0);
    lv_obj_set_flex_flow(buttons, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(buttons, 8, 0);

    bypass_button = UI_Play_CreateButton(buttons, LV_SYMBOL_MUTE, "Bypass", BYPASS_W);
    back_button = UI_Play_CreateButton(buttons, LV_SYMBOL_LEFT, "Back", BACK_W);

    lv_group_focus_obj(bypass_button);

    lv_timer_create(UI_Play_Tick, 60, NULL);
}


// Encoder rotation
void UI_Play_Scroll(MenuDirection_t direction)
{
    UI_Group_Step(play_group, direction == MENU_DOWN);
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
