/*
 * ui_effects.c
 *
 *  Created on: Oct 12, 2026
 *      Author: ewan
 *
 * Effects list, per-effect parameter editor and the whammy target picker.
 *
 * Works in two modes:
 *   - live mode:   edits the effect chain that is playing right now
 *   - preset mode: edits a saved lever preset (and previews it live)
 * The header subtitle always says which one, so they can't be confused.
 */
#include "ui_effects.h"
#include "ui_theme.h"
#include <math.h>
#include "pedal_type.h"
#include "pedal_effect.h"
#include "main.h"
#include "whammy.h"

extern uint8_t chain_length;
extern effect_pair effect_chain[NUM_EFFECTS];
extern Preset presets[NUM_PRESETS];
extern volatile bool bypass_mode;
extern int8_t active_preset_slot;
extern int8_t active_preset_bank;
extern effect preset_whammy_targets[NUM_PRESETS];
extern bool preset_whammy_auto_enabled[NUM_PRESETS];
extern bool live_whammy_auto_enabled;

static int editing_slot = -1;

static void UI_Effects_StashPlaying(void);

/* How a parameter value is shown to the player */
typedef enum {
    FMT_PCT,    /* position inside its range, 0..100 %  */
    FMT_DB,     /* "12 dB"                              */
    FMT_MS,     /* "350 ms"                             */
    FMT_HZ,     /* "850 Hz" / "4.2 kHz"                 */
    FMT_OCT     /* "+1 oct"                             */
} ParamFormat_t;

typedef struct {
    const char *name;
    float min;
    float max;
    float step;
    float *value;
    ParamFormat_t fmt;
    const char *min_label;   /* optional caption under the bar's left end  */
    const char *max_label;   /* optional caption under the bar's right end */
} EffectParam_t;

typedef struct {
    const char *name;
    EffectParam_t *parameters;
    uint8_t count;
    effect dsp_type;
} Effect_t;

static EffectParam_t distortion_ui[] = {
    {"Gain",   0, 40, 1, NULL, FMT_DB},
    {"Level", -40, 0, 1, NULL, FMT_DB}
};

static EffectParam_t reverb_ui[] = {
    {"Room", 0.7f, 0.98f, 0.01f, NULL, FMT_PCT},
    {"Damp", 0.1f, 0.50f, 0.01f, NULL, FMT_PCT},
    {"Mix",  0.0f, 1.00f, 0.01f, NULL, FMT_PCT, "Dry", "Wet"},
    {"Gain", 0,    60,    1,     NULL, FMT_DB}
};

static EffectParam_t delay_ui[] = {
    {"Blend",    0, 1, 0.01f, NULL, FMT_PCT, "Dry", "Wet"},
    {"Sustain",  0, 1.1f, 0.01f, NULL, FMT_PCT},
    {"Time",     50, 672, 5, NULL, FMT_MS},
    {"Record",   0.1f, 2, 0.05f, NULL, FMT_PCT},
    {"Tone",     1739.25f, 17392.53f, 250, NULL, FMT_HZ},
    {"Wow/Flut", 0, 1, 0.01f, NULL, FMT_PCT}
};

static EffectParam_t pitch_ui[] = {
    {"Octave", -PITCH_MAX_OCT, PITCH_MAX_OCT, 1, NULL, FMT_OCT},
    {"Feedback", 0, 0.9f, 0.01f, NULL, FMT_PCT}
};

static EffectParam_t wah_ui[] = {
    {"Position", 0, 100, 1, NULL, FMT_PCT},
    {"Mix",  0.0f, 1.0f, 0.01f, NULL, FMT_PCT, "Dry", "Wet"},
    {"Gain", 0,    60,   1,     NULL, FMT_DB}
};

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

static Effect_t effects[] = {
    {"Distortion", distortion_ui,
        ARRAY_SIZE(distortion_ui), E_DISTORTION},

    {"Reverb", reverb_ui,
        ARRAY_SIZE(reverb_ui), E_REVERB},

    {"Delay", delay_ui,
        ARRAY_SIZE(delay_ui), E_DELAY},

    {"Pitch", pitch_ui,
        ARRAY_SIZE(pitch_ui), E_PITCH},

    {"Wah", wah_ui,
        ARRAY_SIZE(wah_ui), E_WAH}
};

#define MAX_EFFECT_PARAMS 6

/* ======================================================================
 * Value formatting (shared by the editor and the factory preset page)
 * ==================================================================== */

static void UI_FormatValue(const EffectParam_t *p, float value,
                           char *buf, uint32_t len)
{
    switch (p->fmt)
    {
        case FMT_DB:
            lv_snprintf(buf, len, "%ld dB", (long)roundf(value));
            break;

        case FMT_MS:
            lv_snprintf(buf, len, "%ld ms", (long)roundf(value));
            break;

        case FMT_HZ:
        {
            long hz = (long)roundf(value);

            if (hz >= 1000)
            {
                long tenths = (hz + 50) / 100;           /* 0.1 kHz units */
                lv_snprintf(buf, len, "%ld.%ld kHz", tenths / 10, tenths % 10);
            }
            else
            {
                lv_snprintf(buf, len, "%ld Hz", hz);
            }
            break;
        }

        case FMT_OCT:
        {
            long oct = (long)roundf(value);
            lv_snprintf(buf, len, oct > 0 ? "+%ld oct" : "%ld oct", oct);
            break;
        }

        case FMT_PCT:
        default:
        {
            float range = p->max - p->min;
            long pct = range > 0.0f
                ? (long)roundf(100.0f * (value - p->min) / range)
                : 0;

            if (pct < 0)   pct = 0;
            if (pct > 100) pct = 100;

            lv_snprintf(buf, len, "%ld%%", pct);
            break;
        }
    }
}

static int32_t UI_Normalized(const EffectParam_t *p, float value)
{
    float range = p->max - p->min;

    if (range <= 0.0f)
        return 0;

    int32_t n = (int32_t)roundf(1000.0f * (value - p->min) / range);

    if (n < 0)    n = 0;
    if (n > 1000) n = 1000;

    return n;
}

/* ======================================================================
 * Mode handling (live vs. saved preset) - unchanged logic
 * ==================================================================== */

static effect_pair *UI_FindSavedEffect(effect e)
{
    if (editing_slot < 0 ||
        editing_slot >= NUM_PRESETS)
    {
        return NULL;
    }

    Preset *preset = &presets[editing_slot];

    if (preset->chain == NULL)
        return NULL;

    for (int i = 0; i < preset->length; i++)
    {
        if (preset->chain[i].effect_type == e)
        {
            return &preset->chain[i];
        }
    }

    return NULL;
}

void UI_Effects_SetLiveMode(void)
{
    editing_slot = -1;

    for (int i = 0; i < ARRAY_SIZE(effects); i++)
    {
        float *settings =
            pedal_settings(effects[i].dsp_type);

        for (int j = 0; j < effects[i].count; j++)
        {
            effects[i].parameters[j].value =
                &settings[j];
        }
    }
}

bool UI_Effects_SetPresetMode(uint8_t slot)
{
    if (slot >= NUM_PRESETS)
        return false;

    editing_slot = slot;

    for (int i = 0; i < ARRAY_SIZE(effects); i++)
    {
        effect_pair *saved =
            UI_FindSavedEffect(effects[i].dsp_type);

        if (saved == NULL ||
            saved->effect_params.settings == NULL)
        {
            UI_Effects_SetLiveMode();
            return false;
        }

        float *settings =
            saved->effect_params.settings;

        for (int j = 0; j < effects[i].count; j++)
        {
            effects[i].parameters[j].value =
                &settings[j];
        }
    }

    // Keep the manual sound and whatever the bank is playing safe; the
    // preview below overwrites them until the editor is closed
    UI_Effects_StashManual();
    UI_Effects_StashPlaying();

    // Load saved chain into live DSP for preview
    uint32_t pm = __get_PRIMASK();
    __disable_irq();

    chain_length = load_preset(
        presets, slot, effect_chain);

    whammy_set_target(preset_whammy_targets[slot]);
    live_whammy_auto_enabled = preset_whammy_auto_enabled[slot];
    active_preset_slot = slot;
    bypass_mode = false;

    __set_PRIMASK(pm);

    return true;
}

bool UI_Effects_IsPresetMode(void)
{
    return editing_slot >= 0;
}

/* ----------------------------------------------------------------------
 * Manual sound backup
 *
 * Presets play through the same live chain and live settings as the manual
 * Effects menu.  Before a preset takes over (editing one, or switching a
 * bank on) the manual sound is copied aside, and it is put back when the
 * pedal returns to manual mode, so presets never change the manual setup.
 * -------------------------------------------------------------------- */
static struct {
    bool        stored;
    uint8_t     length;
    effect_pair chain[NUM_EFFECTS];
    float       settings[E_WAH + 1][PEDAL_MAX_SETTINGS];
    effect      whammy;
    bool        whammy_auto;
} manual_backup;

void UI_Effects_StashManual(void)
{
    if (manual_backup.stored)
        return;

    uint32_t pm = __get_PRIMASK();
    __disable_irq();

    manual_backup.length = chain_length;
    memcpy(manual_backup.chain, effect_chain, sizeof manual_backup.chain);

    for (int e = E_DISTORTION; e <= E_WAH; e++)
        memcpy(manual_backup.settings[e], pedal_settings((effect)e),
               sizeof manual_backup.settings[e]);

    manual_backup.whammy = whammy_get_target();
    manual_backup.whammy_auto = live_whammy_auto_enabled;
    manual_backup.stored = true;

    __set_PRIMASK(pm);
}

void UI_Effects_RestoreManual(void)
{
    uint32_t pm = __get_PRIMASK();
    __disable_irq();

    if (manual_backup.stored)
    {
        for (int e = E_DISTORTION; e <= E_WAH; e++)
            memcpy(pedal_settings((effect)e), manual_backup.settings[e],
                   sizeof manual_backup.settings[e]);

        // Chain entries point at the live settings, so the copy is valid
        memcpy(effect_chain, manual_backup.chain, sizeof manual_backup.chain);
        chain_length = manual_backup.length;

        whammy_set_target(manual_backup.whammy);
        live_whammy_auto_enabled = manual_backup.whammy_auto;
        manual_backup.stored = false;
    }

    active_preset_slot = -1;
    bypass_mode = false;

    __set_PRIMASK(pm);
}

/* ----------------------------------------------------------------------
 * Preview backup
 *
 * Editing a lever preset plays it so the player can hear the changes, but
 * only while the editor is open.  With a bank on, the sound that was playing
 * before (a lever, or nothing yet) comes back when the editor is closed:
 * presets are only ever switched on by the levers.
 * -------------------------------------------------------------------- */
static struct {
    bool        stored;
    int8_t      slot;
    bool        bypass;
    uint8_t     length;
    effect_pair chain[NUM_EFFECTS];
    float       settings[E_WAH + 1][PEDAL_MAX_SETTINGS];
    effect      whammy;
    bool        whammy_auto;
} playing_backup;

static void UI_Effects_StashPlaying(void)
{
    if (playing_backup.stored)
        return;

    uint32_t pm = __get_PRIMASK();
    __disable_irq();

    playing_backup.slot = active_preset_slot;
    playing_backup.bypass = bypass_mode;
    playing_backup.length = chain_length;
    memcpy(playing_backup.chain, effect_chain, sizeof playing_backup.chain);

    for (int e = E_DISTORTION; e <= E_WAH; e++)
        memcpy(playing_backup.settings[e], pedal_settings((effect)e),
               sizeof playing_backup.settings[e]);

    playing_backup.whammy = whammy_get_target();
    playing_backup.whammy_auto = live_whammy_auto_enabled;
    playing_backup.stored = true;

    __set_PRIMASK(pm);
}

void UI_Effects_EndPreview(void)
{
    UI_Effects_SetLiveMode();

    // Manual mode: the manual sound comes back
    if (active_preset_bank < 0)
    {
        playing_backup.stored = false;
        UI_Effects_RestoreManual();
        return;
    }

    if (!playing_backup.stored)
        return;

    uint32_t pm = __get_PRIMASK();
    __disable_irq();

    int8_t slot = playing_backup.slot;

    if (slot >= 0 && slot < NUM_PRESETS)
    {
        // A lever was playing: reload it, so edits made to it are heard
        chain_length = load_preset(presets, (uint8_t)slot, effect_chain);
        whammy_set_target(preset_whammy_targets[slot]);
        live_whammy_auto_enabled = preset_whammy_auto_enabled[slot];
    }
    else
    {
        // Nothing was playing yet: put that exact state back
        for (int e = E_DISTORTION; e <= E_WAH; e++)
            memcpy(pedal_settings((effect)e), playing_backup.settings[e],
                   sizeof playing_backup.settings[e]);

        memcpy(effect_chain, playing_backup.chain, sizeof playing_backup.chain);
        chain_length = playing_backup.length;

        whammy_set_target(playing_backup.whammy);
        live_whammy_auto_enabled = playing_backup.whammy_auto;
    }

    active_preset_slot = slot;
    bypass_mode = playing_backup.bypass;
    playing_backup.stored = false;

    __set_PRIMASK(pm);
}

static int UI_FindEffect(effect e)
{
    for (int i = 0; i < chain_length; i++)
    {
        if (effect_chain[i].effect_type == e)
        {
            return i;
        }
    }

    return -1;
}

static bool UI_IsEffectEnabled(effect e)
{
    // Editing a saved preset
    if (editing_slot >= 0)
    {
        effect_pair *saved = UI_FindSavedEffect(e);

        if (saved == NULL)
            return false;

        return saved->effect_params.enable;
    }

    // Editing live effects
    int index = UI_FindEffect(e);

    if (index < 0)
        return false;

    return effect_chain[index].effect_params.enable;
}

static int UI_GetEffectOrder(effect e)
{
    effect_pair *chain;
    int length;

    if (editing_slot >= 0)
    {
        chain = presets[editing_slot].chain;
        length = presets[editing_slot].length;
    }
    else
    {
        chain = effect_chain;
        length = chain_length;
    }

    int order = 0;

    for (int i = 0; i < length; i++)
    {
        // Skip disabled effects
        if (!chain[i].effect_params.enable)
            continue;

        if (chain[i].effect_type == E_BYPASS)
            continue;

        order++;

        if (chain[i].effect_type == e)
            return order;
    }

    // Effect is not enabled
    return 0;
}

static void UI_MoveEffectToEnd(
    effect_pair *chain, int index, int length)
{
    if (index < 0 || index >= length)
        return;

    // Preserve the entire effect and its settings pointer
    effect_pair temp = chain[index];

    // Shift remaining effects forward
    for (int i = index; i < length - 1; i++)
    {
        chain[i] = chain[i + 1];
    }

    // Place selected effect at the end
    chain[length - 1] = temp;
}

// The editor uses the saved target for a lever, otherwise the current live target.
static effect UI_Whammy_Target(void)
{
    return editing_slot >= 0 ? preset_whammy_targets[editing_slot]
                             : whammy_get_target();
}

static bool UI_Whammy_AutoEnabled(void)
{
    return editing_slot >= 0 ? preset_whammy_auto_enabled[editing_slot]
                             : live_whammy_auto_enabled;
}

static void UI_Whammy_Store(effect target, bool auto_enabled)
{
    if (editing_slot >= 0)
    {
        preset_whammy_targets[editing_slot] = target;
        preset_whammy_auto_enabled[editing_slot] = auto_enabled;
    }
    live_whammy_auto_enabled = auto_enabled;
    whammy_set_target(target);
}

// Manually disabling the assigned effect also releases the bar.
static void UI_Whammy_OnDisabled(effect e)
{
    if (UI_Whammy_Target() == e)
        UI_Whammy_Store(E_BYPASS, false);
}

static void UI_ToggleEffect(effect e)
{
    uint32_t pm = __get_PRIMASK();
    __disable_irq();

    // Editing a saved preset
    if (editing_slot >= 0)
    {
        Preset *preset = &presets[editing_slot];

        effect_pair *saved = UI_FindSavedEffect(e);

        if (saved != NULL)
        {
            bool enabled = !saved->effect_params.enable;

            saved->effect_params.enable = enabled;
            if (!enabled)
                UI_Whammy_OnDisabled(e);

            // Move enabled effect to end of saved chain
            if (enabled)
            {
                int saved_index = saved - preset->chain;

                UI_MoveEffectToEnd(
                    preset->chain,
                    saved_index,
                    preset->length);
            }

            // Synchronize live preview
            int index = UI_FindEffect(e);

            if (index >= 0)
            {
                effect_chain[index].effect_params.enable =
                    enabled;

                if (enabled)
                {
                    UI_MoveEffectToEnd(
                        effect_chain,
                        index,
                        chain_length);
                }
            }
        }

        __set_PRIMASK(pm);
        return;
    }

    // Editing normal live effects
    int index = UI_FindEffect(e);

    if (index >= 0)
    {
        toggle_effect(effect_chain, index);
        if (!effect_chain[index].effect_params.enable)
            UI_Whammy_OnDisabled(e);

        // If just enabled, move to end of chain
        if (effect_chain[index].effect_params.enable)
        {
            UI_MoveEffectToEnd(
                effect_chain,
                index,
                chain_length);
        }
    }
    else if (chain_length < NUM_EFFECTS)
    {
        params p = {
            .enable = true,
            .settings = pedal_settings(e)
        };

        chain_length = append_effect(
            e, p, effect_chain, chain_length);
    }

    __set_PRIMASK(pm);
}

// Assign a single existing DSP effect, never append a duplicate.
// Effects enabled solely by the bar are disabled when it is released.
static void UI_Whammy_Select(effect target)
{
    uint32_t pm = __get_PRIMASK();
    __disable_irq();

    effect old = UI_Whammy_Target();
    bool old_auto = UI_Whammy_AutoEnabled();
    if (target == old)
    {
        __set_PRIMASK(pm);
        return;
    }

    bool auto_enabled = false;
    if (target != E_BYPASS && !UI_IsEffectEnabled(target))
    {
        UI_ToggleEffect(target);
        if (!UI_IsEffectEnabled(target))
        {
            __set_PRIMASK(pm);
            return; // No available chain entry.
        }
        auto_enabled = true;
    }

    if (old != E_BYPASS && old_auto && UI_IsEffectEnabled(old))
        UI_ToggleEffect(old);

    UI_Whammy_Store(target, auto_enabled);
    __set_PRIMASK(pm);
}

/* Header subtitle: live sound vs. editing a saved lever */
static void UI_Effects_SetContext(lv_obj_t *subtitle)
{
    if (subtitle == NULL)
        return;

    if (editing_slot >= 0)
    {
        int bank = editing_slot / NUM_LEVER_INPUTS;
        int lever = editing_slot % NUM_LEVER_INPUTS;

        lv_label_set_text_fmt(
            subtitle,
            LV_SYMBOL_EDIT " Editing Bank %d  L%d %s",
            bank + 1, lever / 2 + 1,
            lever % 2 == 0 ? LV_SYMBOL_UP : LV_SYMBOL_DOWN);

        lv_obj_set_style_text_color(
            subtitle, lv_color_hex(UI_COL_WARN), 0);
    }
    else
    {
        lv_label_set_text(subtitle, "Live - plays instantly");

        lv_obj_set_style_text_color(
            subtitle, lv_color_hex(UI_COL_TEXT_2), 0);
    }
}

/* ======================================================================
 * Parameter editor
 *
 *   [ Effect            On  (switch) ]   <- focused on open
 *   [ Gain                     12 dB ]
 *   [ ===========------------------- ]
 *   ...
 *   [ <  Back                        ]
 *
 * Press on a parameter = adjust mode (row lights up in the effect color,
 * value gets arrows, hint says "Turn: adjust  Press: done").
 * ==================================================================== */

#define PARAM_ROW_TOGGLE 0      /* row index of the ON/OFF row           */
#define PARAM_ROW_FIRST  1      /* first parameter row                   */

static lv_obj_t *parameter_screen = NULL;
static lv_obj_t *param_title = NULL;
static lv_obj_t *param_subtitle = NULL;
static lv_obj_t *param_footer = NULL;
static lv_obj_t *param_list = NULL;
static lv_group_t *param_group = NULL;

static lv_obj_t *param_rows[MAX_EFFECT_PARAMS + 2];
static lv_obj_t *param_values[MAX_EFFECT_PARAMS];
static lv_obj_t *param_bars[MAX_EFFECT_PARAMS];

static lv_obj_t *toggle_switch = NULL;
static lv_obj_t *toggle_value = NULL;

static Effect_t *active_effect = NULL;

static int8_t selected_param = 0;     /* row index: 0 toggle, 1..count params, count+1 back */
static bool editing = false;
static uint32_t last_adjust_tick = 0;

static int UI_Effect_RowCount(void)
{
    return active_effect->count + 2;
}

static void UI_Effect_UpdateParam(int i)
{
    EffectParam_t *p = &active_effect->parameters[i];
    char text[24];

    UI_FormatValue(p, *p->value, text, sizeof text);

    bool adjusting = editing && selected_param == PARAM_ROW_FIRST + i;

    if (adjusting)
        lv_label_set_text_fmt(param_values[i],
                              LV_SYMBOL_LEFT " %s " LV_SYMBOL_RIGHT, text);
    else
        lv_label_set_text(param_values[i], text);

    lv_bar_set_value(param_bars[i], UI_Normalized(p, *p->value), LV_ANIM_OFF);
}

static void UI_Effect_UpdateFocus(void)
{
    // Highlight the selected row (also scrolls it into view)
    lv_group_focus_obj(param_rows[selected_param]);

    for (int i = 0; i < UI_Effect_RowCount(); i++)
    {
        lv_obj_set_state(param_rows[i], LV_STATE_EDITED,
                         editing && i == selected_param);
    }

    for (int i = 0; i < active_effect->count; i++)
        UI_Effect_UpdateParam(i);

    bool enabled = UI_IsEffectEnabled(active_effect->dsp_type);

    lv_obj_set_state(toggle_switch, LV_STATE_CHECKED, enabled);
    lv_label_set_text(toggle_value, enabled ? "On" : "Off");
    lv_obj_set_style_text_color(
        toggle_value,
        lv_color_hex(enabled ? UI_COL_ON : UI_COL_MUTED), 0);

    // Context-sensitive hint
    if (editing)
        lv_label_set_text(param_footer, UI_HINT_ADJUST);
    else if (selected_param == PARAM_ROW_TOGGLE)
        lv_label_set_text(param_footer, "Press: on/off   Hold: back");
    else if (selected_param == UI_Effect_RowCount() - 1)
        lv_label_set_text(param_footer, "Press: back");
    else
        lv_label_set_text(param_footer, "Press: adjust   Hold: back");
}

void UI_Effects_RefreshLive(void)
{
    if (editing_slot >= 0)
        return;

    if (active_effect == NULL ||
        parameter_screen == NULL)
    {
        return;
    }

    if (lv_screen_active() != parameter_screen)
        return;

    UI_Effect_UpdateFocus();
}

/* Keeps values in sync when something else (e.g. the whammy bar) moves them */
static void UI_Effect_Tick(lv_timer_t *timer)
{
    (void)timer;

    if (active_effect == NULL ||
        lv_screen_active() != parameter_screen)
        return;

    for (int i = 0; i < active_effect->count; i++)
        UI_Effect_UpdateParam(i);
}

static void UI_Effect_InitScreen(void)
{
    parameter_screen = UI_Screen_Create("", &param_title, &param_subtitle);
    param_footer = UI_Footer_Create(parameter_screen, "");
    param_list = UI_List_Create(parameter_screen, UI_LIST_Y, UI_LIST_H);
    param_group = UI_Group_Create();

    lv_timer_create(UI_Effect_Tick, 100, NULL);
}

static lv_obj_t *UI_Effect_CreateParamRow(EffectParam_t *p, int i, uint32_t color)
{
    lv_obj_t *row = UI_Row_Create(param_list, param_group,
                                  NULL, p->name, &param_values[i]);

    // Two lines: name + value on top, full-width bar below
    lv_obj_set_height(row, 50);
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_flex_align(row, LV_FLEX_ALIGN_START,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(row, 7, 0);
    lv_obj_set_style_pad_ver(row, 6, 0);

    lv_obj_set_style_text_font(param_values[i], UI_FONT_MED, 0);
    lv_obj_set_style_text_color(param_values[i], lv_color_hex(UI_COL_TEXT), 0);

    param_bars[i] = UI_Bar_Create(row, lv_pct(100), 6, color);

    // Optional end captions under the bar ("Dry" ... "Wet"), quiet so they
    // read as secondary to the parameter name and value
    if (p->min_label != NULL || p->max_label != NULL)
    {
        lv_obj_set_height(row, 66);

        lv_obj_t *ends = lv_obj_create(row);
        lv_obj_remove_style_all(ends);
        lv_obj_set_size(ends, lv_pct(100), LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(ends, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(ends, LV_FLEX_ALIGN_SPACE_BETWEEN,
                              LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_set_style_margin_top(ends, -4, 0);
        lv_obj_set_clickable(ends, false);
        lv_obj_set_scrollable(ends, false);
        lv_obj_set_style_text_color(ends, lv_color_hex(UI_COL_MUTED), 0);

        lv_obj_t *lo = lv_label_create(ends);
        lv_label_set_text(lo, p->min_label != NULL ? p->min_label : "");

        lv_obj_t *hi = lv_label_create(ends);
        lv_label_set_text(hi, p->max_label != NULL ? p->max_label : "");
    }

    // Adjust mode: whole row glows in the effect color
    lv_obj_set_style_bg_color(row, UI_Tint(color, 85),
                              LV_STATE_FOCUSED | LV_STATE_EDITED);
    lv_obj_set_style_border_color(row, lv_color_hex(color),
                                  LV_STATE_FOCUSED | LV_STATE_EDITED);

    return row;
}

void UI_Effect_Open(EffectMenu_t effect)
{
    if ((unsigned)effect >= ARRAY_SIZE(effects))
        return;

    active_effect = &effects[effect];

    selected_param = PARAM_ROW_TOGGLE;
    editing = false;

    if (parameter_screen == NULL)
        UI_Effect_InitScreen();

    uint32_t color = UI_EffectColorHex(active_effect->dsp_type);

    UI_Label_SetUpper(param_title, active_effect->name);
    lv_obj_set_style_text_color(param_title, lv_color_hex(color), 0);
    UI_Effects_SetContext(param_subtitle);

    // Rebuild the rows (deleted rows leave the group automatically)
    lv_obj_clean(param_list);

    // ON/OFF row
    lv_obj_t *toggle = UI_Row_Create(param_list, param_group,
                                     LV_SYMBOL_POWER, "Effect", &toggle_value);

    lv_obj_set_height(toggle, 40);

    toggle_switch = lv_switch_create(toggle);
    lv_obj_set_size(toggle_switch, 40, 22);
    lv_obj_set_clickable(toggle_switch, false);
    lv_obj_set_style_bg_color(toggle_switch,
        lv_color_hex(UI_COL_RAISED), LV_PART_MAIN);
    lv_obj_set_style_bg_color(toggle_switch,
        lv_color_hex(UI_COL_ON), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(toggle_switch,
        lv_color_white(), LV_PART_KNOB);

    param_rows[PARAM_ROW_TOGGLE] = toggle;

    // Parameter rows
    for (int i = 0; i < active_effect->count; i++)
    {
        param_rows[PARAM_ROW_FIRST + i] =
            UI_Effect_CreateParamRow(&active_effect->parameters[i], i, color);
    }

    // Back row
    param_rows[UI_Effect_RowCount() - 1] =
        UI_Row_Create(param_list, param_group, LV_SYMBOL_LEFT, "Back", NULL);

    lv_obj_scroll_to_y(param_list, 0, LV_ANIM_OFF);
    UI_Effect_UpdateFocus();

    lv_screen_load(parameter_screen);
}

void UI_Effect_Scroll(MenuDirection_t direction)
{
    if (active_effect == NULL)
        return;

    int delta = (direction == MENU_DOWN) ? 1 : -1;

    if (editing)
    {
        int index = selected_param - PARAM_ROW_FIRST;
        EffectParam_t *p = &active_effect->parameters[index];

        // Acceleration: spinning fast moves in bigger steps on long ranges
        uint32_t now = lv_tick_get();
        uint32_t dt = now - last_adjust_tick;
        last_adjust_tick = now;

        float steps_in_range = (p->max - p->min) / p->step;
        int mult = 1;

        if (steps_in_range > 40.0f)
        {
            if (dt < 40)      mult = 6;
            else if (dt < 80) mult = 3;
        }

        float value = *p->value + delta * mult * p->step;

        // Snap to the step grid so values never drift
        value = p->min + roundf((value - p->min) / p->step) * p->step;

        if (value > p->max)
            value = p->max;

        if (value < p->min)
            value = p->min;

        // Update actual parameter storage
        *p->value = value;

        // Synchronize saved parameters with live DSP
        if (editing_slot >= 0)
        {
            float *live =
                pedal_settings(active_effect->dsp_type);

            if (live != NULL)
            {
                live[index] = value;
            }
        }

        UI_Effect_UpdateParam(index);
    }
    else
    {
        selected_param += delta;

        if (selected_param < 0)
            selected_param = 0;

        if (selected_param > UI_Effect_RowCount() - 1)
            selected_param = UI_Effect_RowCount() - 1;

        UI_Effect_UpdateFocus();
    }
}

bool UI_Effect_Enter(void)
{
    if (active_effect == NULL)
        return false;

    if (editing)
    {
        editing = false;
    }
    else if (selected_param == UI_Effect_RowCount() - 1)
    {
        // Return to Effects menu
        return true;
    }
    else if (selected_param == PARAM_ROW_TOGGLE)
    {
        // Toggle effect
        UI_ToggleEffect(active_effect->dsp_type);
    }
    else
    {
        // Enter adjust mode
        editing = true;
        last_adjust_tick = 0;
    }

    UI_Effect_UpdateFocus();

    return false;
}

bool UI_Effect_Back(void)
{
    if (active_effect == NULL)
        return true;

    if (editing)
    {
        editing = false;
        UI_Effect_UpdateFocus();
        return false;
    }

    return true;
}

/* ======================================================================
 * Effects list
 * ==================================================================== */

// First five entries retain the original EffectMenu_t indices.
#define EFFECT_ROW_WHAMMY 5
#define EFFECT_ROW_BACK 6
#define EFFECT_ROW_COUNT 7

static lv_obj_t *effects_screen = NULL;
static lv_obj_t *effects_subtitle = NULL;
static lv_obj_t *effect_items[EFFECT_ROW_COUNT];
static lv_obj_t *effect_values[EFFECT_ROW_COUNT];
static lv_obj_t *effect_dots[EFFECT_ROW_WHAMMY];
static lv_group_t *effects_group = NULL;

static void UI_EffectsMenu_Init(void)
{
    effects_screen = UI_Screen_Create("Effects", NULL, &effects_subtitle);
    UI_Footer_Create(effects_screen, "Press: open   Hold: back");

    lv_obj_t *list = UI_List_Create(effects_screen, UI_LIST_Y, UI_LIST_H);

    effects_group = UI_Group_Create();

    for (int i = 0; i < ARRAY_SIZE(effects); i++)
    {
        effect_items[i] = UI_Row_Create(list, effects_group, NULL,
                                        effects[i].name, &effect_values[i]);

        // On/off status dot at the right end, after the chain number
        effect_dots[i] = UI_Dot_Create(effect_items[i], 10, UI_COL_MUTED);
    }

    effect_items[EFFECT_ROW_WHAMMY] =
        UI_Row_Create(list, effects_group, LV_SYMBOL_CHARGE, "Whammy bar",
                      &effect_values[EFFECT_ROW_WHAMMY]);

    effect_items[EFFECT_ROW_BACK] =
        UI_Row_Create(list, effects_group, LV_SYMBOL_LEFT, "Back",
                      &effect_values[EFFECT_ROW_BACK]);

    lv_group_focus_obj(effect_items[EFFECT_MENU_DISTORTION]);
}

/* ======================================================================
 * Whammy target picker
 * ==================================================================== */

#define WHAMMY_ROW_COUNT 7
#define WHAMMY_ROW_BACK 6
static lv_obj_t *whammy_screen = NULL;
static lv_obj_t *whammy_subtitle = NULL;
static lv_obj_t *whammy_live_bar = NULL;
static lv_group_t *whammy_group = NULL;
static lv_obj_t *whammy_items[WHAMMY_ROW_COUNT];
static lv_obj_t *whammy_checks[WHAMMY_ROW_BACK];
static bool whammy_menu_open = false;

static const char *whammy_names[] = {
    "Off", "Pitch", "Wah", "Distortion", "Reverb", "Delay", "Back"
};
static const effect whammy_targets[] = {
    E_BYPASS, E_PITCH, E_WAH, E_DISTORTION, E_REVERB, E_DELAY
};

static const char *UI_Whammy_Name(effect target)
{
    for (int i = 0; i < WHAMMY_ROW_BACK; i++)
        if (whammy_targets[i] == target)
            return whammy_names[i];
    return "Off";
}

static void UI_Whammy_Refresh(void)
{
    effect target = UI_Whammy_Target();

    for (int i = 0; i < WHAMMY_ROW_BACK; i++)
    {
        bool selected = (whammy_targets[i] == target);

        lv_label_set_text(whammy_checks[i], selected ? LV_SYMBOL_OK : "");
    }
}

/* Live bar position, so the player can see the bar is alive */
static void UI_Whammy_Tick(lv_timer_t *timer)
{
    (void)timer;

    if (whammy_screen == NULL || lv_screen_active() != whammy_screen)
        return;

    lv_bar_set_value(whammy_live_bar,
                     (int32_t)(whammy_position() * 1000.0f), LV_ANIM_OFF);
}

static void UI_Whammy_Init(void)
{
    whammy_screen = UI_Screen_Create("Whammy bar", NULL, &whammy_subtitle);
    lv_label_set_text(whammy_subtitle, "Choose what the bar controls");

    // Thin live position bar under the header
    whammy_live_bar = UI_Bar_Create(whammy_screen, UI_CONTENT_W, 4, UI_COL_ACCENT);
    UI_Bar_SetGradient(whammy_live_bar, UI_COL_ACCENT, UI_COL_PITCH);
    lv_obj_align(whammy_live_bar, LV_ALIGN_TOP_MID, 0, UI_HEADER_H);

    UI_Footer_Create(whammy_screen, "Press: choose   Hold: back");

    lv_obj_t *list = UI_List_Create(whammy_screen, UI_LIST_Y + 10, UI_LIST_H - 10);

    whammy_group = UI_Group_Create();

    for (int i = 0; i < WHAMMY_ROW_COUNT; i++)
    {
        const char *icon = (i == 0) ? LV_SYMBOL_CLOSE
                         : (i == WHAMMY_ROW_BACK) ? LV_SYMBOL_LEFT
                         : NULL;
        lv_obj_t *value = NULL;

        whammy_items[i] = UI_Row_Create(list, whammy_group, icon,
                                        whammy_names[i], &value);

        if (i > 0 && i < WHAMMY_ROW_BACK)
            UI_Row_AddSwatch(whammy_items[i], UI_EffectColor(whammy_targets[i]));

        if (i < WHAMMY_ROW_BACK)
        {
            whammy_checks[i] = value;
            lv_obj_set_style_text_color(value, lv_color_hex(UI_COL_ON), 0);
        }
    }

    lv_timer_create(UI_Whammy_Tick, 60, NULL);
}

static void UI_Whammy_Open(void)
{
    effect target = UI_Whammy_Target();
    whammy_menu_open = true;
    // Editing a preset: keep the amber "Editing ..." reminder.
    if (UI_Effects_IsPresetMode())
        UI_Effects_SetContext(whammy_subtitle);
    else
    {
        lv_label_set_text(whammy_subtitle, "Choose what the bar controls");
        lv_obj_set_style_text_color(whammy_subtitle, lv_color_hex(UI_COL_TEXT_2), 0);
    }
    UI_Whammy_Refresh();
    lv_group_focus_obj(whammy_items[0]);
    for (int i = 0; i < WHAMMY_ROW_BACK; i++)
    {
        if (whammy_targets[i] == target)
        {
            lv_group_focus_obj(whammy_items[i]);
            break;
        }
    }
    lv_screen_load(whammy_screen);
}

static void UI_Effects_UpdateIndicators(void)
{
    UI_Effects_SetContext(effects_subtitle);

    // Whammy assignment, in the target's color
    effect target = UI_Whammy_Target();
    lv_obj_t *wv = effect_values[EFFECT_ROW_WHAMMY];

    lv_label_set_text(wv, UI_Whammy_Name(target));
    lv_obj_set_style_text_color(
        wv,
        target == E_BYPASS ? lv_color_hex(UI_COL_MUTED) : UI_EffectColor(target),
        0);

    for (int i = 0; i < ARRAY_SIZE(effects); i++)
    {
        int order =
            UI_GetEffectOrder(effects[i].dsp_type);

        bool enabled = (order > 0);

        // Green dot + "2" = on and 2nd in the chain; grey dot alone = off
        if (enabled)
            lv_label_set_text_fmt(effect_values[i], "%d", order);
        else
            lv_label_set_text(effect_values[i], "");

        lv_obj_set_style_text_color(effect_values[i],
                                    lv_color_hex(UI_COL_ON), 0);
        lv_obj_set_style_bg_color(
            effect_dots[i],
            lv_color_hex(enabled ? UI_COL_ON : UI_COL_MUTED), 0);
    }
}

void UI_Effects_Init(void)
{
    UI_Effects_SetLiveMode();

    UI_EffectsMenu_Init();
    UI_Whammy_Init();
}

lv_obj_t *UI_Effects_GetScreen(void)
{
    whammy_menu_open = false;
    UI_Effects_UpdateIndicators();

    return effects_screen;
}

void UI_Effects_Scroll(MenuDirection_t direction)
{
    lv_group_t *group = whammy_menu_open ? whammy_group : effects_group;

    UI_Group_Step(group, direction == MENU_DOWN);
}

static void UI_Whammy_Close(void)
{
    lv_screen_load(UI_Effects_GetScreen());
    lv_group_focus_obj(effect_items[EFFECT_ROW_WHAMMY]);
}

// Called before the normal Effects-menu Enter handling in ui.c.
// No new Screen_t or EffectMenu_t values are needed.
bool UI_Effects_HandleWhammyEnter(void)
{
    if (whammy_menu_open)
    {
        lv_obj_t *selected = lv_group_get_focused(whammy_group);

        for (int i = 0; i < WHAMMY_ROW_BACK; i++)
        {
            if (selected == whammy_items[i])
            {
                // Choose and go straight back: the Effects list shows the result
                UI_Whammy_Select(whammy_targets[i]);
                break;
            }
        }

        UI_Whammy_Close();
        return true;
    }

    if (effects_group != NULL &&
        lv_group_get_focused(effects_group) == effect_items[EFFECT_ROW_WHAMMY])
    {
        UI_Whammy_Open();
        return true;
    }
    return false;
}

bool UI_Effects_HandleWhammyBack(void)
{
    if (!whammy_menu_open)
        return false;

    UI_Whammy_Close();
    return true;
}

EffectMenu_t UI_Effects_GetSelection(void)
{
    if (effects_group == NULL)
        return EFFECT_MENU_BACK;

    lv_obj_t *selected = lv_group_get_focused(effects_group);

    // Only the original effect entries are returned as EffectMenu_t values.
    for (int i = 0; i < EFFECT_ROW_WHAMMY; i++)
    {
        if (selected == effect_items[i])
            return (EffectMenu_t)i;
    }

    return EFFECT_MENU_BACK;
}

/* ----------------------------------------------------------------------
 * Read-only access to the parameter table (used by the factory preset
 * detail page so it shows the same names, units and formats as the editor)
 * -------------------------------------------------------------------- */
static const Effect_t *UI_Effects_Find(effect e)
{
    for (unsigned i = 0; i < ARRAY_SIZE(effects); i++)
    {
        if (effects[i].dsp_type == e)
            return &effects[i];
    }

    return NULL;
}

const char *UI_Effects_Name(effect e)
{
    const Effect_t *fx = UI_Effects_Find(e);

    return fx != NULL ? fx->name : "";
}

uint8_t UI_Effects_ParamCount(effect e)
{
    const Effect_t *fx = UI_Effects_Find(e);

    return fx != NULL ? fx->count : 0;
}

const char *UI_Effects_ParamName(effect e, uint8_t index)
{
    const Effect_t *fx = UI_Effects_Find(e);

    if (fx == NULL || index >= fx->count)
        return "";

    return fx->parameters[index].name;
}

// Value only, formatted like the parameter screen ("12 dB", "45%", ...)
void UI_Effects_FormatValue(
    effect e, uint8_t index, float value, char *buf, uint32_t len)
{
    const Effect_t *fx = UI_Effects_Find(e);

    if (fx == NULL || index >= fx->count)
    {
        if (len > 0)
            buf[0] = '\0';
        return;
    }

    UI_FormatValue(&fx->parameters[index], value, buf, len);
}

// "Name value", formatted like the parameter screen.
void UI_Effects_FormatParam(
    effect e, uint8_t index, float value, char *buf, uint32_t len)
{
    char v[24];

    UI_Effects_FormatValue(e, index, value, v, sizeof v);

    lv_snprintf(buf, len, "%s %s", UI_Effects_ParamName(e, index), v);
}
