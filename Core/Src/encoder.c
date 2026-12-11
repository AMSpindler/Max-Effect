/*
 * encoder.c
 *
 *  Created on: Oct 12, 2026
 *      Author: ewan
 *
 * Rotary encoder (TIM2 in encoder mode) + push button (EXTI on ENC_SW).
 *
 * Button events:
 *   - ENCODER_PRESSED     short press, sent when the button is released
 *   - ENCODER_LONG_PRESS  sent once as soon as the button has been held for
 *                         ENCODER_LONG_PRESS_MS; the following release is ignored
 * Turning the knob while the button is down cancels the press (no event), so
 * thumb pressure while spinning never triggers a click.
 */


#include "encoder.h"
#include "main.h"
#include <stdbool.h>

//extern timer setup
extern TIM_HandleTypeDef htim2;

#define COUNTS_PER_DETENT 4
#define DEBOUNCE_MS       35
#define ROTATION_LOCK_MS  120

typedef enum {
    BTN_IDLE,       // released
    BTN_PENDING,    // edge seen, waiting for the debounce time
    BTN_DOWN,       // solidly pressed, timing short vs. long
    BTN_SWALLOW     // event already sent / cancelled, wait for release
} ButtonState_t;

static uint32_t previous_count = 0;
static int32_t accumulated_counts = 0;

static volatile uint8_t button_irq = 0;

static ButtonState_t button_state = BTN_IDLE;
static uint32_t button_time = 0;
static uint32_t last_rotation_time = 0;

void Encoder_Init(void)
{
    HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);

    previous_count =
        (uint16_t)__HAL_TIM_GET_COUNTER(&htim2);

    accumulated_counts = 0;
    button_irq = 0;
    button_state = BTN_IDLE;
    last_rotation_time = 0;
}

void Encoder_ButtonIRQ(void)
{
    button_irq = 1;
}

static bool Encoder_ButtonReleased(void)
{
    return HAL_GPIO_ReadPin(ENC_SW_GPIO_Port, ENC_SW_Pin) == GPIO_PIN_SET;
}

EncoderEvent_t Encoder_GetEvent(void)
{
    uint32_t now = HAL_GetTick();

    // 1. Process hardware encoder rotation
    uint16_t current_count =
        (uint16_t)__HAL_TIM_GET_COUNTER(&htim2);

    int16_t delta =
        (int16_t)(previous_count - current_count);

    previous_count = current_count;

    if((delta > 0 && accumulated_counts < 0) || (delta < 0 && accumulated_counts > 0)){
    	accumulated_counts = 0;
    }

    accumulated_counts += delta;

    EncoderEvent_t rot_event = ENCODER_NONE;
    if(accumulated_counts >= COUNTS_PER_DETENT)
    {
        accumulated_counts -= COUNTS_PER_DETENT;
        // Clamp excess accumulation to prevent trailing scroll overshoot when spinning fast
        if (accumulated_counts > COUNTS_PER_DETENT * 2) {
            accumulated_counts = COUNTS_PER_DETENT * 2;
        }
        last_rotation_time = now;
        rot_event = ENCODER_CW;
    }
    else if(accumulated_counts <= -COUNTS_PER_DETENT)
    {
        accumulated_counts += COUNTS_PER_DETENT;
        if (accumulated_counts < -COUNTS_PER_DETENT * 2) {
            accumulated_counts = -COUNTS_PER_DETENT * 2;
        }
        last_rotation_time = now;
        rot_event = ENCODER_CCW;
    }

    // 2. Push button state machine
    // If the encoder was turned recently, suppress clicks caused by shaft
    // wobble or downward thumb pressure while spinning fast.
    bool rotating = (now - last_rotation_time < ROTATION_LOCK_MS);
    bool irq = button_irq;
    button_irq = 0;

    switch (button_state)
    {
        case BTN_IDLE:
            if (irq && !rotating)
            {
                button_time = now;
                button_state = BTN_PENDING;
            }
            break;

        case BTN_PENDING:
            if (rotating || Encoder_ButtonReleased())
                button_state = Encoder_ButtonReleased() ? BTN_IDLE : BTN_SWALLOW;
            else if (now - button_time >= DEBOUNCE_MS)
            {
                button_time = now;          // start of the solid press
                button_state = BTN_DOWN;
            }
            break;

        case BTN_DOWN:
            if (rotating)
            {
                button_state = BTN_SWALLOW; // turned while held: cancel
            }
            else if (Encoder_ButtonReleased())
            {
                button_state = BTN_IDLE;
                return ENCODER_PRESSED;
            }
            else if (now - button_time >= ENCODER_LONG_PRESS_MS)
            {
                button_state = BTN_SWALLOW;
                return ENCODER_LONG_PRESS;
            }
            break;

        case BTN_SWALLOW:
            if (Encoder_ButtonReleased())
                button_state = BTN_IDLE;
            break;
    }

    return rot_event;
}
