/*
 * battery.h
 *
 *  Created on: Dec 9, 2026
 *      Author: aidansp
 *
 * Covers battery.h / battery.c.
 *
 * Battery level from Battery_Sense (PC4 = ADC1_INP4).
 *
 *   ADC1's regular group runs continuously for the whammy bar (whammy.c).
 *   The battery is read as an INJECTED conversion started by software: the
 *   hardware slots it in between whammy conversions, so the whammy DMA stream
 *   keeps running and whammy.c needs no changes.
 *
 * Battery: 1S Li-ion / LiPo through a 1:2 divider (pin = battery / 2).
 */
#ifndef BATTERY_H
#define BATTERY_H

#include <stdint.h>
#include <stdbool.h>

/* ---- tunables ----------------------------------------------------------- */
#ifndef BATTERY_VREF
#define BATTERY_VREF          3.3f   /* ADC reference (VDDA), volts             */
#endif
#ifndef BATTERY_DIVIDER
#define BATTERY_DIVIDER       2.0f   /* battery volts / pin volts               */
#endif
#ifndef BATTERY_CAL
#define BATTERY_CAL           1.0f   /* trim: multimeter volts / battery_volts  */
#endif
#ifndef BATTERY_CRITICAL_PCT
#define BATTERY_CRITICAL_PCT  5      /* at or below: icon blinks (~3.5 V)       */
#endif
#ifndef BATTERY_ABSENT_V
#define BATTERY_ABSENT_V      2.5f   /* below: no battery / sense not connected */
#endif
#define BATTERY_NUM_BARS      3      /* high / medium / low */

/* Debug: latest averaged raw reading and filtered voltage (watch these in the
 * debugger to calibrate BATTERY_CAL against a multimeter). */
extern volatile uint16_t battery_raw;
extern volatile float    battery_volts;

/* Configure the injected channel.  Call once BEFORE whammy_start(): the ADC
 * configuration can only be written while no conversion is running. */
void  battery_init(void);

/* Take a new reading and update the filtered level.  Main loop only (it polls
 * the ADC for well under a millisecond). */
void  battery_update(void);

float   battery_voltage(void);   /* filtered battery voltage, volts          */
uint8_t battery_percent(void);   /* 0..100                                    */
uint8_t battery_bars(void);      /* 1..BATTERY_NUM_BARS (with hysteresis)     */
bool    battery_critical(void);  /* about to die: blink the icon              */
bool    battery_present(void);   /* false when the reading is implausibly low */

#endif /* BATTERY_H */
