/*
 * ui.c
 *
 *  Created on: Oct 12, 2026, migrated from single file
 *      Author: ewan
 *
 * Screen navigation + the Home dashboard.
 *
 * Controls (same everywhere):
 *   turn  = move the highlight / change a value
 *   press = select
 *   hold  = back (leaves adjust mode first)
 *
 * Home:
 *   +-------------------------------+
 *   | NOW PLAYING           [LIVE]  |
 *   | Bank 2  Lever 1 ^             |
 *   | [DST][DLY][REV]               |
 *   +-------------------------------+
 *   > Play                 Live view
 *   ~ Effects                  2 on   <- locked while a preset bank is on
 *   = Presets                Bank 2
 *   ! Tuner
 */

#include "ui.h"
#include "ui_theme.h"
#include "ui_toast.h"
#include "ui_effects.h"
#include "ui_tuner.h"
#include "ui_presets.h"
#include "ui_play.h"
#include "ui_battery.h"
#include "pedal_type.h"
#include "factory_presets.h"

extern volatile bool tuner_mode;
extern int8_t active_preset_bank;
extern int8_t active_preset_slot;
extern volatile bool bypass_mode;
extern uint8_t chain_length;
extern effect_pair effect_chain[NUM_EFFECTS];

#define SPLASH_MS 900

LV_IMAGE_DECLARE(ui_img_splash_cat);

// Current active screen
static Screen_t active_screen = SCREEN_MAIN;

// Input is ignored until the splash has faded out
static bool ui_ready = false;

// LVGL heap health, for CubeIDE Live Expressions (updated every second).
// If free_biggest drops near 24 KB, layer/gradient draws start failing.
volatile uint8_t ui_lvgl_mem_used_pct = 0;
volatile uint32_t ui_lvgl_mem_free_biggest = 0;
volatile uint8_t ui_lvgl_mem_frag_pct = 0;

static void UI_MemWatch(lv_timer_t *timer)
{
    (void)timer;

    lv_mem_monitor_t mon;

    lv_mem_monitor(&mon);
    ui_lvgl_mem_used_pct = mon.used_pct;
    ui_lvgl_mem_free_biggest = (uint32_t)mon.free_biggest_size;
    ui_lvgl_mem_frag_pct = mon.frag_pct;
}

//Screens
static lv_obj_t *main_screen = NULL;

// Main menu objects
static lv_obj_t *menu_items[4];
static lv_group_t *menu_group = NULL;

// Now-playing card
#define HOME_CHAIN_PILLS 5
static lv_obj_t *home_mode_label = NULL;
static lv_obj_t *home_status_pill = NULL;
static lv_obj_t *home_chain_pills[HOME_CHAIN_PILLS];
static lv_obj_t *home_clean_label = NULL;

// Menu names
static const char *menu_names[] = {
    "Play",
    "Effects",
    "Presets",
    "Tuner"
};

static const char *menu_icons[] = {
    LV_SYMBOL_PLAY,
    LV_SYMBOL_AUDIO,
    LV_SYMBOL_LIST,
    LV_SYMBOL_BELL
};

/* ======================================================================
 * Splash
 * ==================================================================== */

static void UI_Splash_Done(lv_timer_t *timer)
{
    (void)timer;
    ui_ready = true;
}

static void UI_Splash_Show(void)
{
    // The display's default screen becomes the splash; it is deleted
    // automatically when the Home screen has faded in.
    lv_obj_t *splash = lv_screen_active();

    lv_obj_clean(splash);
    lv_obj_set_style_bg_color(splash, lv_color_hex(UI_COL_BG), 0);
    lv_obj_set_style_bg_opa(splash, LV_OPA_COVER, 0);
    lv_obj_set_scrollable(splash, false);

    // Landscape: the cat on the left, the logo centered in the right half
    // (x offsets are from the screen center, so +70 centers on x = 210)

    // The cat (RGB565, already blended onto UI_COL_BG)
    lv_obj_t *cat = lv_image_create(splash);
    lv_image_set_src(cat, &ui_img_splash_cat);
    lv_obj_align(cat, LV_ALIGN_LEFT_MID, 8, -10);

    lv_obj_t *max = UI_Label_Create(splash, UI_FONT_HUGE, UI_COL_ACCENT, "MAX");
    lv_obj_align(max, LV_ALIGN_TOP_MID, 70, 58);

    lv_obj_t *effect = UI_Label_Create(splash, UI_FONT_TITLE, UI_COL_TEXT, "EFFECT");
    lv_obj_set_style_text_letter_space(effect, 8, 0);
    lv_obj_align(effect, LV_ALIGN_TOP_MID, 74, 110);

    lv_obj_t *line = lv_obj_create(splash);
    lv_obj_remove_style_all(line);
    lv_obj_set_size(line, 60, 3);
    lv_obj_set_style_bg_color(line, lv_color_hex(UI_COL_ACCENT), 0);
    lv_obj_set_style_bg_opa(line, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(line, 2, 0);
    lv_obj_align(line, LV_ALIGN_TOP_MID, 70, 134);

    lv_obj_t *tag = UI_Label_Create(splash, UI_FONT_SMALL, UI_COL_MUTED,
                                    "Guitar multi-effects");
    lv_obj_align(tag, LV_ALIGN_BOTTOM_MID, 0, -14);

    // Draw it right away so it is visible while the rest of the system boots
    lv_refr_now(NULL);
}

/* ======================================================================
 * Home dashboard
 * ==================================================================== */

/* Landscape Home: status card on the left, menu on the right.
 *
 *   +---------+  [> Play     ]
 *   | BANK 1  |  [  Effects  ]
 *   | Bank 1  |  [  Presets  ]
 *   | L1 ^    |  [  Tuner    ]
 *   | DST REV |
 *   +---------+
 */
#define HOME_CARD_W  108

static void UI_Home_CreateCard(lv_obj_t *screen)
{
    lv_obj_t *card = UI_Card_Create(screen);

    lv_obj_set_size(card, HOME_CARD_W, UI_LIST_H - 4);
    lv_obj_set_pos(card, UI_SIDE_PAD, UI_HEADER_H + 2);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(card, LV_FLEX_ALIGN_START,
                          LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
    lv_obj_set_style_pad_row(card, 8, 0);

    // Status pill: LIVE / BYPASSED / BANK n / FACTORY
    home_status_pill = UI_Pill_Create(card, "LIVE", UI_COL_ON);

    // What is playing (may wrap to a second line)
    home_mode_label = UI_Label_Create(card, UI_FONT_BODY, UI_COL_TEXT, "");
    lv_obj_set_width(home_mode_label, lv_pct(100));
    lv_label_set_long_mode(home_mode_label, LV_LABEL_LONG_MODE_WRAP);

    // Chain as colored tags in processing order, wrapping two per line
    lv_obj_t *chain = lv_obj_create(card);

    lv_obj_remove_style_all(chain);
    lv_obj_set_size(chain, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(chain, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_flex_align(chain, LV_FLEX_ALIGN_START,
                          LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_START);
    lv_obj_set_style_pad_column(chain, 4, 0);
    lv_obj_set_style_pad_row(chain, 4, 0);
    lv_obj_set_scrollable(chain, false);

    for (int i = 0; i < HOME_CHAIN_PILLS; i++)
    {
        home_chain_pills[i] = UI_Pill_Create(chain, "", UI_COL_MUTED);
        lv_obj_set_style_pad_hor(home_chain_pills[i], 4, 0);
        lv_obj_set_hidden(home_chain_pills[i], true);
    }

    home_clean_label = UI_Label_Create(chain, UI_FONT_SMALL, UI_COL_MUTED,
                                       LV_SYMBOL_AUDIO "  Clean signal");
    lv_obj_set_width(home_clean_label, lv_pct(100));
    lv_label_set_long_mode(home_clean_label, LV_LABEL_LONG_MODE_WRAP);
}

void UI_Home_Refresh(void)
{
    if (home_mode_label == NULL)
        return;

    bool bank_on = active_preset_bank >= 0;

    // What is playing
    if (active_preset_slot >= 0 && bank_on)
    {
        int bank = active_preset_slot / NUM_LEVER_INPUTS;
        int lever = active_preset_slot % NUM_LEVER_INPUTS;

        if (bank == FACTORY_BANK)
            lv_label_set_text(home_mode_label, factory_preset_name(lever));
        else
            lv_label_set_text_fmt(home_mode_label, "Bank %d  L%d %s",
                                  bank + 1, lever / 2 + 1,
                                  lever % 2 == 0 ? LV_SYMBOL_UP : LV_SYMBOL_DOWN);
    }
    else if (bank_on)
    {
        lv_label_set_text(home_mode_label, "Pick a lever");
    }
    else
    {
        lv_label_set_text(home_mode_label, "Manual");
    }

    // Status pill
    if (bypass_mode)
        UI_Pill_Set(home_status_pill, "BYPASSED", UI_COL_WARN);
    else if (active_preset_bank == FACTORY_BANK)
        UI_Pill_Set(home_status_pill, "FACTORY", UI_COL_ACCENT);
    else if (bank_on)
    {
        char text[12];
        lv_snprintf(text, sizeof text, "BANK %d", active_preset_bank + 1);
        UI_Pill_Set(home_status_pill, text, UI_COL_ACCENT);
    }
    else
        UI_Pill_Set(home_status_pill, "LIVE", UI_COL_ON);

    // Chain
    int count = 0;

    for (int i = 0; i < chain_length && count < HOME_CHAIN_PILLS; i++)
    {
        effect e = effect_chain[i].effect_type;

        if (!effect_chain[i].effect_params.enable || e == E_BYPASS)
            continue;

        UI_Pill_Set(home_chain_pills[count], UI_EffectShort(e),
                    bypass_mode ? UI_COL_MUTED : UI_EffectColorHex(e));
        lv_obj_set_hidden(home_chain_pills[count], false);
        count++;
    }

    for (int i = count; i < HOME_CHAIN_PILLS; i++)
        lv_obj_set_hidden(home_chain_pills[i], true);

    lv_obj_set_hidden(home_clean_label, count != 0);

    // The menu rows are too narrow for values in landscape; the card above
    // already shows the bypass state, the active bank and the effects.

    // Effects is intentionally locked while a preset bank is active, so the
    // sound can't be changed by accident (dimmed row + closed-eye icon).
    lv_label_set_text(UI_Row_Icon(menu_items[MENU_EFFECTS]),
                      bank_on ? LV_SYMBOL_EYE_CLOSE : LV_SYMBOL_AUDIO);
}

void UI_MainMenu_Init(void)
{
    main_screen = UI_Screen_Create("Max Effect", NULL, NULL);

    // Delete previous menu group if one exists
    if(menu_group != NULL) {
        lv_group_delete(menu_group);
        menu_group = NULL;
    }

    UI_Home_CreateCard(main_screen);

    // Create LVGL menu group
    menu_group = UI_Group_Create();

    // Menu to the right of the card: 4 rows x 36 + 3 gaps x 6 + list
    // padding 8 = UI_LIST_H exactly
    int32_t list_x = UI_SIDE_PAD + HOME_CARD_W;
    lv_obj_t *list = UI_List_Create(main_screen, UI_LIST_Y, UI_LIST_H);

    lv_obj_set_pos(list, list_x, UI_LIST_Y);
    lv_obj_set_width(list, UI_SCREEN_W - UI_SIDE_PAD - list_x);
    lv_obj_set_scrollable(list, false);

    for(int i = 0; i < 4; i++)
    {
        menu_items[i] = UI_Row_Create(list, menu_group, menu_icons[i],
                                      menu_names[i], NULL);
    }

    UI_Footer_Create(main_screen, "Turn: choose   Press: open");

    // Focus first menu option
    lv_group_focus_obj(menu_items[MENU_LOOPS]);
}

void UI_Init(void)
{
    UI_Theme_Init();

    UI_Splash_Show();

    UI_MainMenu_Init();
    UI_Effects_Init();
    UI_Play_Init();
    UI_Presets_Init();
    UI_Tuner_Init();

    // Battery icon and toasts on the top layer: shown over every screen
    UI_Battery_Init();
    UI_Toast_Init();

    UI_MainMenu_Refresh();

    // Fade from the splash to Home; the splash screen is deleted afterwards
    lv_screen_load_anim(main_screen, LV_SCREEN_LOAD_ANIM_FADE_IN,
                        300, SPLASH_MS, true);

    lv_timer_t *t = lv_timer_create(UI_Splash_Done, SPLASH_MS + 320, NULL);
    lv_timer_set_repeat_count(t, 1);

    lv_timer_create(UI_MemWatch, 1000, NULL);
    UI_MemWatch(NULL);

    active_screen = SCREEN_MAIN;
}

void UI_Menu_Scroll(MenuDirection_t direction)
{
    if (!ui_ready)
        return;

    if (active_screen == SCREEN_MAIN)
    {
        UI_Group_Step(menu_group, direction == MENU_DOWN);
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

void UI_MainMenu_Refresh(void)
{
    if (active_preset_bank >= 0)
    {
        // Disable normal Effects menu (intentional: protects the preset sound)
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

    UI_Home_Refresh();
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
			UI_Tuner_SetFrequency(0.0);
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

// Leaving the Effects list: back to the lever page when a preset was being
// edited, otherwise Home.  Same for the Back row and for hold-to-go-back.
static void UI_Effects_Leave(void)
{
	if (UI_Effects_IsPresetMode())
	{
	    // The preview is over: bring back what played before (the manual
	    // sound, or the bank's current lever).  Only the levers switch
	    // presets on.
	    UI_Effects_EndPreview();

	    UI_Presets_ShowLevers();

	    UI_SetScreen(SCREEN_PRESETS);
	}
    else
    {
        UI_SetScreen(SCREEN_MAIN);
    }
}

void UI_Menu_Enter(void)
{
    if (!ui_ready)
        return;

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
            	    // Clears the playing slot / bypass, and brings back the
            	    // manual sound if a preset ever replaced it
            	    UI_Effects_RestoreManual();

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
                UI_Effects_Leave();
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

// Hold = back, one level up from wherever you are.
void UI_Menu_Back(void)
{
    if (!ui_ready)
        return;

    switch (active_screen)
    {
        case SCREEN_EFFECTS:
            if (!UI_Effects_HandleWhammyBack())
                UI_Effects_Leave();
            break;

        case SCREEN_EFFECT_PARAM:
            if (UI_Effect_Back())
                UI_SetScreen(SCREEN_EFFECTS);
            break;

        case SCREEN_PRESETS:
            if (UI_Presets_Back() == PRESET_EXIT)
                UI_SetScreen(SCREEN_MAIN);
            break;

        case SCREEN_LOOPER:
        case SCREEN_TUNER:
            UI_SetScreen(SCREEN_MAIN);
            break;

        case SCREEN_MAIN:
        default:
            break;
    }
}

// A lever loaded a preset (called from the main loop).
void UI_Notify_PresetLoaded(uint8_t slot)
{
    UI_Effects_RefreshLive();
    UI_Play_Refresh();
    UI_Home_Refresh();
    UI_Toast_PresetLoaded(slot);
}

Screen_t UI_GetScreen(void)
{
    return active_screen;
}
