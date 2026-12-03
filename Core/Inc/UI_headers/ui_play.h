/*
 * ui_play.h
 *
 *  Created on: Dec 2, 2026
 *      Author: ewan
 */

#ifndef INC_UI_HEADERS_UI_PLAY_H_
#define INC_UI_HEADERS_UI_PLAY_H_

#include "ui.h"

void UI_Play_Init(void);
void UI_Play_Refresh(void);
void UI_Play_Scroll(MenuDirection_t direction);

bool UI_Play_Enter(void);

lv_obj_t *UI_Play_GetScreen(void);


#endif /* INC_UI_HEADERS_UI_PLAY_H_ */
