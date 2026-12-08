/*
 * ui.c
 *
 *  Created on: Oct 12, 2026, migrated from single file
 *      Author: ewan
 */

#include "ui.h"
#include "ui_effects.h"
#include "ui_tuner.h"
#include "ui_presets.h"
#include "ui_play.h"

// Implemented in ui_effects.c; handles the Whammy submenu internally.
extern bool UI_Effects_HandleWhammyEnter(void);

extern volatile bool tuner_mode;
extern int8_t active_preset_bank;
extern int8_t active_preset_slot;
extern volatile bool bypass_mode;

// Current active screen
static Screen_t active_screen = SCREEN_MAIN;

//Screens
static lv_obj_t *main_screen = NULL;

//static lv_obj_t *effects_screen = NULL; defined in own header/implementation
//static lv_obj_t *loop_screen = NULL;


// Main menu objects
static lv_obj_t *menu_items[4];
static lv_group_t *menu_group = NULL;

// Menu names
static const char *menu_names[] = {
    "Play",
    "Effects",
    "Presets",
    "Tuner"
};

void UI_Init(void)
{
    UI_MainMenu_Init();
    UI_Effects_Init();
    UI_Play_Init();
    UI_Presets_Init();
    UI_Tuner_Init();

    lv_screen_load(main_screen);

    active_screen = SCREEN_MAIN;
}

void UI_MainMenu_Init(void)
{
    main_screen = lv_screen_active();

    lv_obj_t *screen = main_screen;

    // Clear previous screen contents
    lv_obj_clean(screen);

    // Delete previous menu group if one exists
    if(menu_group != NULL) {
        lv_group_delete(menu_group);
        menu_group = NULL;
    }

    // Background
    lv_obj_set_style_bg_color(
        screen,
        lv_color_hex(0x151D29),
        0
    );

    // Title
    lv_obj_t *title = lv_label_create(screen);

    lv_label_set_text(title, "Max Effect");

    lv_obj_set_style_text_color(
        title,
        lv_color_hex(0xFFFFFF),
        0
    );

    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 12);

    // Create LVGL menu group
    menu_group = lv_group_create();
    lv_group_set_wrap(menu_group, false);

    // Create four menu buttons
    for(int i = 0; i < 4; i++)
    {
        menu_items[i] = lv_button_create(screen);

        lv_obj_set_size(menu_items[i], 200, 45);

        lv_obj_align(
            menu_items[i],
            LV_ALIGN_TOP_MID,
            0,
            55 + i * 52
        );

        // Default color
        lv_obj_set_style_bg_color(menu_items[i], lv_color_hex(0x8582AB), LV_STATE_DEFAULT);

        // Focused color
        lv_obj_set_style_bg_color(menu_items[i], lv_color_hex(0xA858C4), LV_STATE_FOCUSED);

        // Pressed color
        lv_obj_set_style_bg_color(menu_items[i], lv_color_hex(0x9933BD), LV_STATE_PRESSED);

        // Button label
        lv_obj_t *label = lv_label_create(menu_items[i]);

        //label is lv_obj_t *label = lv_obj_get_child(menu_items[i], 0);
        lv_label_set_text(label, menu_names[i]);

        lv_obj_center(label);

        // Add button to navigation group
        lv_group_add_obj(menu_group, menu_items[i]);

        lv_obj_set_style_bg_color(
            menu_items[i],
            lv_color_hex(0x384153),
            LV_STATE_DISABLED);

        lv_obj_set_style_text_color(
            menu_items[i],
            lv_color_hex(0x69717F),
            LV_STATE_DISABLED);
    }

    // Focus first menu option
    lv_group_focus_obj(menu_items[MENU_LOOPS]);
}

//void UI_LoopMenu_Init(void){
//	loop_screen = lv_obj_create(NULL);
//	lv_obj_set_style_bg_color(loop_screen, lv_color_hex(0x151D29), 0);
//	lv_obj_t *title = lv_label_create(loop_screen);
//	lv_label_set_text(title, "Looper");
//	lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), 0);
//	lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 12);
//}

//void UI_PresetsMenu_Init(void){
//	presets_screen = lv_obj_create(NULL);
//	lv_obj_set_style_bg_color(presets_screen, lv_color_hex(0x151D29), 0);
//	lv_obj_t *title = lv_label_create(presets_screen);
//	lv_label_set_text(title, "Presets");
//	lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), 0);
//	lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 12);
//}


void UI_Menu_Scroll(MenuDirection_t direction)
{
    if (active_screen == SCREEN_MAIN)
    {
        if (menu_group == NULL)
            return;

        if (direction == MENU_DOWN)
            lv_group_focus_next(menu_group);
        else if (direction == MENU_UP)
            lv_group_focus_prev(menu_group);
    }
    else if (active_screen == SCREEN_EFFECTS)
    {
        UI_Effects_Scroll(direction);
    }
    else if (active_screen == SCREEN_EFFECT_PARAM)
    {
        UI_Effect_Scroll(direction);
    }
    else if (active_screen == SCREEN_PRESETS)
    {
        UI_Presets_Scroll(direction);
    }
    else if (active_screen == SCREEN_LOOPER)
    {
        UI_Play_Scroll(direction);
    }
}

static void UI_MainMenu_Refresh(void)
{
    if (active_preset_bank >= 0)
    {
        // Disable normal Effects menu
        lv_obj_add_state(
            menu_items[MENU_EFFECTS],
            LV_STATE_DISABLED);

        // Move focus away from disabled button
        if (lv_group_get_focused(menu_group) ==
            menu_items[MENU_EFFECTS])
        {
            lv_group_focus_obj(
                menu_items[MENU_LOOPS]);
        }
    }
    else
    {
        // Enable normal Effects menu
        lv_obj_remove_state(
            menu_items[MENU_EFFECTS],
            LV_STATE_DISABLED);
    }
}

void UI_SetScreen(Screen_t screen){

	tuner_mode = (screen == SCREEN_TUNER);
	switch(screen){
		case SCREEN_MAIN:
			UI_MainMenu_Refresh();
			lv_screen_load(main_screen);
			active_screen = SCREEN_MAIN;
			break;

		case SCREEN_EFFECTS:
			lv_screen_load(UI_Effects_GetScreen());
			active_screen = SCREEN_EFFECTS;
			break;
		case SCREEN_LOOPER:

		    lv_screen_load(UI_Play_GetScreen());

		    active_screen = SCREEN_LOOPER;

		    UI_Play_Refresh();

		    break;
		case SCREEN_TUNER:
			lv_screen_load(UI_Tuner_GetScreen());
			active_screen = SCREEN_TUNER;
			break;
		case SCREEN_PRESETS:
		    lv_screen_load(UI_Presets_GetScreen());
		    active_screen = SCREEN_PRESETS;
		    break;
		default:
			break;
	}
}


void UI_Menu_Enter(void)
{
    switch (active_screen)
    {
        case SCREEN_MAIN:
        {
            lv_obj_t *selected =
                lv_group_get_focused(menu_group);

            if (selected == menu_items[MENU_EFFECTS])
            {
            	if (active_preset_bank < 0)
            	{
            	    active_preset_slot = -1;
            	    bypass_mode = false;

            	    UI_Effects_SetLiveMode();

            	    UI_SetScreen(SCREEN_EFFECTS);
            	}
            }
            else if (selected == menu_items[MENU_LOOPS])
            {
                UI_SetScreen(SCREEN_LOOPER);
            }
            else if (selected == menu_items[MENU_PRESETS])
            {
                UI_Presets_ShowBanks();

                UI_SetScreen(SCREEN_PRESETS);
            }
            else if (selected == menu_items[MENU_TUNER])
            {
                UI_SetScreen(SCREEN_TUNER);
            }

            break;
        }

        case SCREEN_PRESETS:
        {
            int result = UI_Presets_Enter();

            if (result == PRESET_EXIT)
            {
                UI_SetScreen(SCREEN_MAIN);
            }
            else if (result >= 0)
            {
                if (UI_Effects_SetPresetMode(result))
                {
                    UI_SetScreen(SCREEN_EFFECTS);
                }
            }

            break;
        }

        case SCREEN_EFFECTS:
        {
            if (UI_Effects_HandleWhammyEnter())
                break;

            EffectMenu_t selected =
                UI_Effects_GetSelection();

            if (selected == EFFECT_MENU_BACK)
            {
            	if (UI_Effects_IsPresetMode())
            	{
            	    UI_Effects_SetLiveMode();

            	    UI_Presets_ShowLevers();

            	    UI_SetScreen(SCREEN_PRESETS);
            	}
                else
                {
                    UI_SetScreen(SCREEN_MAIN);
                }
            }
            else
            {
                UI_Effect_Open(selected);

                active_screen = SCREEN_EFFECT_PARAM;
            }

            break;
        }

        case SCREEN_EFFECT_PARAM:
        {
            if (UI_Effect_Enter())
            {
                UI_SetScreen(SCREEN_EFFECTS);
            }

            break;
        }

        case SCREEN_LOOPER:
        {
            if (UI_Play_Enter())
            {
                UI_SetScreen(SCREEN_MAIN);
            }

            break;
        }

        case SCREEN_TUNER:
        {
            UI_SetScreen(SCREEN_MAIN);

            break;
        }

        default:
            break;
    }
}

Screen_t UI_GetScreen(void)
{
    return active_screen;
}
