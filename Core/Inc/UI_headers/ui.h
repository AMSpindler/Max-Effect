/*
 * ui.h
 *
 *  Created on: Oct 12, 2026
 *      Author: ewan
 */

#ifndef UI_H
#define UI_H

#include "lvgl.h"

typedef enum{
	SCREEN_MAIN,
	SCREEN_EFFECTS,
	SCREEN_DISTORTION,
	SCREEN_WAH,
	SCREEN_LOOPER,
	SCREEN_PRESETS,
	SCREEN_TUNER,
	SCREEN_EFFECT_PARAM
} Screen_t;

typedef enum{
	MENU_LOOPS = 0,
	MENU_EFFECTS,
	MENU_PRESETS,
	MENU_TUNER
} Menu_t;

typedef enum{
	MENU_UP,
	MENU_DOWN
} MenuDirection_t;

//UI Init
void UI_Init(void);

//Screen Functions
void UI_MainMenu_Init(void);

void UI_LoopMenu_Init(void);
void UI_PresetsMenu_Init(void);

void UI_MainMenu_Refresh(void);
void UI_Home_Refresh(void);

//Navigation
void UI_Menu_Scroll(MenuDirection_t direction);
void UI_SetScreen(Screen_t screen);
void UI_Menu_Enter(void);
void UI_Menu_Back(void);          // encoder held: one level back
Screen_t UI_GetScreen(void);

// A lever loaded a preset slot: refresh screens + show a toast.
void UI_Notify_PresetLoaded(uint8_t slot);

#endif /* INC_UI_H_ */
