/*
 * encoder.c
 *
 *  Created on: Oct 12, 2026
 *      Author: ewan
 */


#include "encoder.h"
#include "main.h"
#include <stdbool.h>

//extern timer setup
extern TIM_HandleTypeDef htim2;

#define COUNTS_PER_DETENT 4

static uint32_t previous_count = 0;
static int32_t accumulated_counts = 0;

static volatile uint8_t button_irq = 0;

static uint8_t button_pending = 0;
static uint32_t button_irq_time = 0;
static uint8_t button_held = 0;
static uint32_t last_rotation_time = 0;

void Encoder_Init(void)
{
    HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);

    previous_count =
        (uint16_t)__HAL_TIM_GET_COUNTER(&htim2);

    accumulated_counts = 0;
    button_irq = 0;
    button_pending = 0;
    button_held = 0;
    last_rotation_time = 0;
}

void Encoder_ButtonIRQ(void)
{
    button_irq = 1;
}

EncoderEvent_t Encoder_GetEvent(void)
{
    uint32_t now = HAL_GetTick();

    // 1. Process TIM1 hardware encoder rotation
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

    // 2. Handle push-button with rotation-lockout & continuous debounce
    // If the encoder was turned recently (within 120 ms), suppress button clicks caused
    // by mechanical shaft wobble or downward thumb pressure while spinning fast.
    bool rotating = (now - last_rotation_time < 120);

    if(button_irq)
    {
        button_irq = 0;
        if(!button_held && !rotating)
        {
            button_irq_time = now;
            button_pending = 1;
        }
    }

    // If button was pending but released before debounce time, or if rotation occurred, cancel it
    if(button_pending)
    {
        if(rotating || HAL_GPIO_ReadPin(ENC_SW_GPIO_Port, ENC_SW_Pin) == GPIO_PIN_SET)
        {
            button_pending = 0;
        }
        else if(now - button_irq_time >= 35) // Must stay solidly pressed for 35 ms
        {
            button_pending = 0;
            button_held = 1;
            return ENCODER_PRESSED;
        }
    }

    // Re-arm once the button is released
    if(button_held &&
       HAL_GPIO_ReadPin(ENC_SW_GPIO_Port,
                       ENC_SW_Pin) == GPIO_PIN_SET)
    {
        button_held = 0;
    }

    return rot_event;
}
