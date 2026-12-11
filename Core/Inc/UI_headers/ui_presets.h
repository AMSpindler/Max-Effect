/*
 * ui_presets.h
 *
 *  Created on: Dec 2, 2026
 *      Author: ewan
 */

#ifndef INC_UI_HEADERS_UI_PRESETS_H_
#define INC_UI_HEADERS_UI_PRESETS_H_

#include "ui.h"

#define PRESET_EXIT  (-2)
#define PRESET_STAY  (-1)

void UI_Presets_Init(void);

void UI_Presets_ShowBanks(void);
void UI_Presets_ShowLevers(void);

void UI_Presets_Scroll(MenuDirection_t direction);

int UI_Presets_Enter(void);

// Hold-to-go-back: detail -> levers -> banks; returns PRESET_EXIT on the bank list.
int UI_Presets_Back(void);

lv_obj_t *UI_Presets_GetScreen(void);



#endif /* INC_UI_HEADERS_UI_PRESETS_H_ */
