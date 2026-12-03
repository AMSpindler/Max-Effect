/*
 * ui_effects.c
 *
 *  Created on: Oct 12, 2026
 *      Author: ewan
 */
#include "ui_effects.h"
#include <math.h>
#include "pedal_type.h"
#include "pedal_effect.h"
#include "main.h"

extern uint8_t chain_length;
extern effect_pair effect_chain[NUM_EFFECTS];
extern Preset presets[NUM_PRESETS];
extern volatile bool bypass_mode;
extern int8_t active_preset_slot;

static int editing_slot = -1;

typedef struct {
    const char *name;
    float min;
    float max;
    float step;
    float *value;
    const char *unit;
} EffectParam_t;

typedef struct {
    const char *name;
    EffectParam_t *parameters;
    uint8_t count;
    effect dsp_type;
} Effect_t;

static EffectParam_t distortion_ui[] = {
    {"Gain",   0, 40, 1, NULL, "dB"},
    {"Level", -40, 0, 1, NULL, "dB"}
};

static EffectParam_t reverb_ui[] = {
    {"Room", 0.7f, 0.98f, 0.01f, NULL, ""},
    {"Damp", 0.1f, 0.50f, 0.01f, NULL, ""},
    {"Dry",  0.7f, 0.90f, 0.01f, NULL, ""},
    {"Wet",  0.5f, 1.00f, 0.01f, NULL, ""}
};

static EffectParam_t delay_ui[] = {
    {"Blend",    0, 1, 0.01f, NULL, ""},
    {"Sustain",  0, 1.1f, 0.01f, NULL, ""},
    {"Time",     50, 672, 5, NULL, "ms"},
    {"Record",   0.1f, 2, 0.05f, NULL, ""},
    {"Tone",     1739.25f, 17392.53f, 250, NULL, "Hz"},
    {"Wow/Flut", 0, 1, 0.01f, NULL, ""}
};

static EffectParam_t pitch_ui[] = {
    {"Octave", -2, 2, 1, NULL, ""},
    {"Feedback", 0, 0.9f, 0.01f, NULL, ""}
};

static EffectParam_t wah_ui[] = {
    {"Position", 0, 100, 1, NULL, "%"},
    {"Dry", 0.1f, 0.4f, 0.01f, NULL, ""},
    {"Wet", 0.6f, 1.0f, 0.01f, NULL, ""}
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

static lv_obj_t *parameter_screen = NULL;

static lv_obj_t *param_arcs[MAX_EFFECT_PARAMS];
static lv_obj_t *param_labels[MAX_EFFECT_PARAMS];
static lv_obj_t *param_containers[MAX_EFFECT_PARAMS];

static lv_obj_t *back_label = NULL;
static lv_obj_t *toggle_label = NULL;

static Effect_t *active_effect = NULL;

static int8_t selected_param = 0;
static bool editing = false;

static void UI_Effect_UpdateParam(int i)
{
    EffectParam_t *p = &active_effect->parameters[i];

    float value = *p->value;

    int32_t normalized = (int32_t)roundf(
        100.0f * (value - p->min) /
        (p->max - p->min)
    );

    lv_arc_set_value(param_arcs[i], normalized);

    // Display decimal parameters
    if (p->step < 1.0f)
    {
        int32_t scaled = (int32_t)roundf(value * 100.0f);

        lv_label_set_text_fmt(
            param_labels[i],
            "%ld.%02ld %s",
            (long)(scaled / 100),
            (long)(scaled % 100),
            p->unit
        );
    }
    // Display integer parameters
    else
    {
        lv_label_set_text_fmt(
            param_labels[i],
            "%ld %s",
            (long)roundf(value),
            p->unit
        );
    }
}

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

    // Load saved chain into live DSP for preview
    uint32_t pm = __get_PRIMASK();
    __disable_irq();

    chain_length = load_preset(
        presets, slot, effect_chain);

    active_preset_slot = slot;
    bypass_mode = false;

    __set_PRIMASK(pm);

    return true;
}

bool UI_Effects_IsPresetMode(void)
{
    return editing_slot >= 0;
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

static void UI_Effect_UpdateFocus(void)
{
    for (int i = 0; i < active_effect->count; i++)
    {
        bool selected = (selected_param == i);

        lv_color_t color = lv_color_hex(
            selected && editing ? 0x4ADE80 : 0xA858C4
        );

        lv_obj_set_style_border_width(
            param_containers[i], selected ? 2 : 0, 0);

        lv_obj_set_style_border_color(
            param_containers[i], color, 0);

        lv_obj_set_style_arc_color(
            param_arcs[i], color, LV_PART_INDICATOR);
    }

    bool enabled = UI_IsEffectEnabled(active_effect->dsp_type);

    lv_label_set_text(toggle_label,
        enabled ? "Effect: ON" : "Effect: OFF");

    lv_obj_set_style_text_color(
        toggle_label,
        lv_color_hex(enabled ?
                     0x4ADE80 : 0x8582AB), 0);

    lv_obj_set_style_text_color(
        back_label, lv_color_hex(0x8582AB), 0);

    lv_obj_set_style_outline_width(
        toggle_label,
        selected_param == active_effect->count ? 2 : 0, 0);

    lv_obj_set_style_outline_width(
        back_label,
        selected_param == active_effect->count + 1 ? 2 : 0, 0);

    lv_obj_set_style_outline_color(
        toggle_label, lv_color_hex(0xA858C4), 0);

    lv_obj_set_style_outline_color(
        back_label, lv_color_hex(0xA858C4), 0);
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

    for (int i = 0; i < active_effect->count; i++)
    {
        UI_Effect_UpdateParam(i);
    }

    UI_Effect_UpdateFocus();
}

void UI_Effect_Open(EffectMenu_t effect)
{
    if ((unsigned)effect >= ARRAY_SIZE(effects))
        return;

    active_effect = &effects[effect];

    selected_param = 0;
    editing = false;

    if (parameter_screen == NULL)
        parameter_screen = lv_obj_create(NULL);

    lv_obj_clean(parameter_screen);

    lv_obj_set_style_bg_color(
        parameter_screen, lv_color_hex(0x151D29), 0);

    lv_obj_set_scrollable(parameter_screen, false);

    // Title
    lv_obj_t *title = lv_label_create(parameter_screen);

    lv_label_set_text(title, active_effect->name);

    lv_obj_set_style_text_color(
        title, lv_color_hex(0xFFFFFF), 0);

    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 8);

    int cols = (active_effect->count <= 3) ? 1 : 2;
    int rows = (active_effect->count + cols - 1) / cols;

    int cell_w = 224/cols;
    int cell_h = 210/rows;

    int arc_size;

    if(cols == 1){
    	arc_size = (rows == 2) ? 80 : 52;
    }
    else{
    	arc_size = (rows == 2) ? 65 : 42;
    }

    int arc_width = (cols == 1 && rows == 2) ? 9 : 5;

    int text_offset = (rows == 3) ? 15 : 40;

    // Create parameter knobs
    for (int i = 0; i < active_effect->count; i++)
    {
        EffectParam_t *p = &active_effect->parameters[i];

        int x = 8 + (i % cols) * cell_w;
        int y = 34 + (i / cols) * cell_h;

        // Container
        param_containers[i] = lv_obj_create(parameter_screen);

        lv_obj_set_size(param_containers[i], cell_w - 4, cell_h - 4);

        lv_obj_align(param_containers[i],
                     LV_ALIGN_TOP_LEFT, x, y);

        lv_obj_set_style_bg_opa(
            param_containers[i], LV_OPA_TRANSP, 0);

        lv_obj_set_style_pad_all(param_containers[i], 0, 0);
        lv_obj_set_style_radius(param_containers[i], 8, 0);
        lv_obj_set_scrollable(param_containers[i], false);

        // Arc
        param_arcs[i] = lv_arc_create(param_containers[i]);

        lv_obj_set_size(param_arcs[i], arc_size, arc_size);

        if(cols == 1){
        	lv_obj_align(param_arcs[i], LV_ALIGN_LEFT_MID, 15, 0);
        }
        else if(rows == 2){
        	lv_obj_align(param_arcs[i], LV_ALIGN_TOP_MID, 0, 6);
        }
        else{
        	lv_obj_align(param_arcs[i], LV_ALIGN_LEFT_MID, 5, -7);
        }

        lv_arc_set_range(param_arcs[i], 0, 100);
        lv_arc_set_rotation(param_arcs[i], 135);
        lv_arc_set_bg_angles(param_arcs[i], 0, 270);

        lv_obj_set_style_arc_color(
            param_arcs[i], lv_color_hex(0x384153),
            LV_PART_MAIN);

        lv_obj_set_style_arc_width(
            param_arcs[i], arc_width, LV_PART_MAIN);

        lv_obj_set_style_arc_width(
            param_arcs[i], arc_width, LV_PART_INDICATOR);

        lv_obj_set_style_bg_color(
            param_arcs[i], lv_color_hex(0xFFFFFF),
            LV_PART_KNOB);

        lv_obj_set_style_pad_all(
            param_arcs[i], 0, LV_PART_KNOB);

        lv_obj_set_clickable(param_arcs[i], false);

        // Parameter name
        lv_obj_t *name = lv_label_create(param_containers[i]);

        lv_label_set_text(name, p->name);

        lv_obj_set_style_text_color(
            name, lv_color_hex(0xFFFFFF), 0);

        if(cols == 1){
        	lv_obj_align(name, LV_ALIGN_CENTER, text_offset, -12);
        }
        else{
        	lv_obj_align(name, LV_ALIGN_BOTTOM_MID, 0, -3);
        }

        // Parameter value
        param_labels[i] = lv_label_create(param_containers[i]);

        lv_obj_set_style_text_color(
            param_labels[i], lv_color_hex(0x8582AB), 0);

        if(cols == 1){
        	lv_obj_set_width(param_labels[i], 110);
        	lv_obj_set_style_text_align(param_labels[i], LV_TEXT_ALIGN_CENTER, 0);
        	lv_obj_align(param_labels[i], LV_ALIGN_CENTER, text_offset, 12);
        }
        else if(rows == 2){
        	lv_obj_set_width(param_labels[i], 55);
        	lv_obj_set_style_text_align(param_labels[i], LV_TEXT_ALIGN_CENTER, 0);
        	lv_obj_align_to(param_labels[i], param_arcs[i], LV_ALIGN_CENTER, 0, 0);
        }
        else{
        	lv_obj_set_width(param_labels[i], 55);
        	lv_obj_align(param_labels[i], LV_ALIGN_RIGHT_MID, -2, -7);
        }
        lv_label_set_long_mode(param_labels[i], LV_LABEL_LONG_WRAP);

        UI_Effect_UpdateParam(i);
    }

    // Toggle effect
    toggle_label = lv_label_create(parameter_screen);

    lv_obj_align(toggle_label,
                 LV_ALIGN_BOTTOM_LEFT, 12, -10);

    // Back
    back_label = lv_label_create(parameter_screen);

    lv_label_set_text(back_label, "Back");

    lv_obj_align(back_label,
                 LV_ALIGN_BOTTOM_RIGHT, -18, -10);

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
        EffectParam_t *p =
            &active_effect->parameters[selected_param];

        float value = *p->value + delta * p->step;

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
                live[selected_param] = value;
            }
        }

        UI_Effect_UpdateParam(selected_param);
    }
    else
    {
        selected_param += delta;

        if (selected_param < 0)
            selected_param = 0;

        if (selected_param > active_effect->count + 1)
            selected_param = active_effect->count + 1;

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
    else if (selected_param == active_effect->count + 1)
    {
        // Return to Effects menu
        return true;
    }
    else if (selected_param == active_effect->count)
    {
        // Toggle effect
        UI_ToggleEffect(active_effect->dsp_type);
    }
    else
    {
        // Enter editing mode
        editing = true;
    }

    UI_Effect_UpdateFocus();

    return false;
}

static lv_obj_t *effects_screen = NULL;
//other screens tbh

//Menu object
static lv_obj_t *effect_items[6];
static lv_group_t *effects_group = NULL;
static lv_obj_t *effect_indicators[5];
static lv_obj_t *effect_order_labels[5];

static const char *effect_names[] = {
		"Distortion",
		"Reverb",
		"Delay",
		"Pitch",
		"Wah",
		"Back"
};


static void UI_EffectsMenu_Init(void)
{
    effects_screen = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        effects_screen, lv_color_hex(0x151D29), 0);

    lv_obj_set_scrollable(effects_screen, false);

    lv_obj_t *title = lv_label_create(effects_screen);

    lv_label_set_text(title, "Effects");

    lv_obj_set_style_text_color(
        title, lv_color_hex(0xFFFFFF), 0);

    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 10);

    effects_group = lv_group_create();
    lv_group_set_wrap(effects_group, false);

    for (int i = 0; i < 6; i++)
    {
        effect_items[i] = lv_button_create(effects_screen);

        lv_obj_set_size(effect_items[i], 200, 34);

        lv_obj_align(
            effect_items[i], LV_ALIGN_TOP_MID,
            0, 40 + i * 38);

        lv_obj_set_style_bg_color(
            effect_items[i], lv_color_hex(0x8582AB),
            LV_STATE_DEFAULT);

        lv_obj_set_style_bg_color(
            effect_items[i], lv_color_hex(0xA858C4),
            LV_STATE_FOCUSED);

        lv_obj_t *label = lv_label_create(effect_items[i]);

        lv_label_set_text(label, effect_names[i]);
        lv_obj_center(label);

        // Effect ON/OFF indicator and order number
        if (i < ARRAY_SIZE(effects))
        {
            effect_indicators[i] =
                lv_obj_create(effect_items[i]);

            lv_obj_set_size(effect_indicators[i], 12, 12);

            lv_obj_align(
                effect_indicators[i],
                LV_ALIGN_RIGHT_MID, -8, 0);

            lv_obj_set_style_radius(
                effect_indicators[i], LV_RADIUS_CIRCLE, 0);

            lv_obj_set_style_border_width(
                effect_indicators[i], 0, 0);

            lv_obj_set_style_pad_all(
                effect_indicators[i], 0, 0);

            lv_obj_set_style_bg_opa(
                effect_indicators[i], LV_OPA_COVER, 0);

            lv_obj_set_style_bg_color(
                effect_indicators[i],
                lv_color_hex(0x384153), 0);

            lv_obj_set_scrollable(effect_indicators[i], false);
            lv_obj_set_clickable(effect_indicators[i], false);

            // Effect processing order label
            effect_order_labels[i] =
                lv_label_create(effect_items[i]);

            lv_label_set_text(effect_order_labels[i], "");

            lv_obj_set_style_text_color(
                effect_order_labels[i],
                lv_color_hex(0x4ADE80), 0);

            lv_obj_align_to(
                effect_order_labels[i],
                effect_indicators[i],
                LV_ALIGN_OUT_LEFT_MID, -12, 0);
        }

        lv_group_add_obj(effects_group, effect_items[i]);
    }

    lv_group_focus_obj(effect_items[EFFECT_MENU_DISTORTION]);
}

static void UI_Effects_UpdateIndicators(void)
{
    for (int i = 0; i < ARRAY_SIZE(effects); i++)
    {
        if (effect_indicators[i] == NULL)
            continue;

        int order =
            UI_GetEffectOrder(effects[i].dsp_type);

        bool enabled = (order > 0);

        // Update circle color
        lv_obj_set_style_bg_color(
            effect_indicators[i],
            lv_color_hex(enabled ?
                         0x4ADE80 : 0x384153),
            0);

        // Update processing order number
        if (enabled)
        {
            lv_label_set_text_fmt(
                effect_order_labels[i],
                "%d", order);
        }
        else
        {
            lv_label_set_text(
                effect_order_labels[i], "");
        }
    }
}

void UI_Effects_Init(void)
{
    UI_Effects_SetLiveMode();

    UI_EffectsMenu_Init();
}

lv_obj_t *UI_Effects_GetScreen(void)
{
    UI_Effects_UpdateIndicators();

    return effects_screen;
}

void UI_Effects_Scroll(MenuDirection_t direction)
{
    if (effects_group == NULL)
        return;

    if (direction == MENU_DOWN)
        lv_group_focus_next(effects_group);
    else if (direction == MENU_UP)
        lv_group_focus_prev(effects_group);
}

EffectMenu_t UI_Effects_GetSelection(void)
{
    if (effects_group == NULL)
        return EFFECT_MENU_BACK;

    lv_obj_t *selected = lv_group_get_focused(effects_group);

    for (int i = 0; i < 6; i++)
    {
        if (selected == effect_items[i])
            return (EffectMenu_t)i;
    }

    return EFFECT_MENU_BACK;
}
