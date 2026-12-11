/*
 * ui.effects.h
 *
 *  Created on: Oct 12, 2026
 *      Author: ewan
 */

#ifndef UI_EFFECTS
#define UI_EFFECTS

#include "lvgl.h"
#include "ui.h"
#include "pedal_type.h"
#include <stdbool.h>

typedef enum{
	EFFECT_MENU_DISTORTION,
	EFFECT_MENU_REVERB,
	EFFECT_MENU_DELAY,
	EFFECT_MENU_PITCH,
	EFFECT_MENU_WAH,
	EFFECT_MENU_BACK
} EffectMenu_t;

void UI_Effect_Open(EffectMenu_t effect);
void UI_Effect_Scroll(MenuDirection_t direction);
bool UI_Effect_Enter(void);
// Hold-to-go-back on the parameter screen. Leaves adjust mode first;
// returns true when the screen should close (back to the Effects list).
bool UI_Effect_Back(void);

// Whammy target submenu (lives on the Effects screen)
bool UI_Effects_HandleWhammyEnter(void);
bool UI_Effects_HandleWhammyBack(void);   // true if the submenu was open (now closed)

//Init effects menu
void UI_Effects_Init(void);

//effects.c screens
lv_obj_t *UI_Effects_GetScreen(void);

//distortion
lv_obj_t *UI_Distortion_GetScreen(void);
void UI_Distortion_Scroll(MenuDirection_t direction); //navigation
bool UI_Distortion_Enter(void); //back button

//navigation
void UI_Effects_Scroll(MenuDirection_t direction);
EffectMenu_t UI_Effects_GetSelection(void);

void UI_Distortion_SetParam(uint8_t index, int32_t value);

//Wah screen
lv_obj_t *UI_Wah_GetScreen(void);
void UI_Wah_Scroll(MenuDirection_t direction);
bool UI_Wah_Enter(void);
void UI_Wah_GetSettings(float *frequency, bool *enabled);
params* UI_Wah_GetParams(void);
bool UI_Wah_IsEnabled(void);

void UI_Effects_SetLiveMode(void);

bool UI_Effects_SetPresetMode(uint8_t slot);

bool UI_Effects_IsPresetMode(void);

// Manual-mode sound backup: stash before a preset takes over the live
// chain, restore when returning to manual mode (bank off / editor closed).
void UI_Effects_StashManual(void);
void UI_Effects_RestoreManual(void);
// Closing the lever-preset editor: stop the preview and bring back what was
// playing before it (the manual sound, or the bank's current lever / silence)
void UI_Effects_EndPreview(void);
void UI_Effects_RefreshLive(void);

// Read-only parameter info (same names/units/format as the editor)
const char *UI_Effects_Name(effect e);
uint8_t UI_Effects_ParamCount(effect e);
const char *UI_Effects_ParamName(effect e, uint8_t index);
void UI_Effects_FormatValue(
    effect e, uint8_t index, float value, char *buf, uint32_t len);
void UI_Effects_FormatParam(
    effect e, uint8_t index, float value, char *buf, uint32_t len);


#endif /* SRC_UI_EFFECTS_H_ */
