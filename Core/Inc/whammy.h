/*
 * whammy.h / whammy.c
 *
 * Whammy bar (Hall-effect potentiometer on PB1 = ADC1 channel 5) -> one
 * parameter of the selected effect.
 *
 *   ADC1 runs continuously and DMA keeps the last WHAMMY_DMA_LEN conversions
 *   in a circular buffer.  whammy_update() is called once per audio block from
 *   Process_audio() (same context as the DSP, so there is no race with the
 *   audio): it averages the buffer, filters and normalises it, and when the
 *   bar has moved it writes the mapped value into the settings array of the
 *   effect chosen with whammy_set_target().
 *
 *   Which parameter each effect uses, and its range, is the whammy_map[] table
 *   in whammy.c.
 *
 * Wiring: the pin must never see more than VDDA (3.3 V).  A Hall sensor
 * powered from 5 V can output up to ~4.5 V, so put a divider (e.g. 6.8k top /
 * 10k bottom = x0.6) plus ~100 nF to ground at the pin.  The reading is
 * ratiometric to the 5 V rail, so calibrate the end points (whammy_set_range).
 */
#ifndef WHAMMY_H
#define WHAMMY_H

#include <stdint.h>
#include <stdbool.h>
#include "pedal_type.h"            /* effect, effect_pair */

/* ---- tunables (override with -D) ---------------------------------------- */
#ifndef WHAMMY_DMA_LEN
#define WHAMMY_DMA_LEN      32u       /* ADC samples kept; averaged every update  */
#endif
#ifndef WHAMMY_RAW_MIN
#define WHAMMY_RAW_MIN      3000u     /* raw 16-bit reading with the bar at rest  */
#endif
#ifndef WHAMMY_RAW_MAX
#define WHAMMY_RAW_MAX      58000u    /* raw 16-bit reading with the bar fully down */
#endif
#ifndef WHAMMY_INVERT
#define WHAMMY_INVERT       0         /* 1 = swap the direction                    */
#endif
#ifndef WHAMMY_FILTER
#define WHAMMY_FILTER       0.1f     /* one-pole smoothing per update (0..1, higher = faster) */
#endif
#ifndef WHAMMY_DEADBAND
#define WHAMMY_DEADBAND     0.004f    /* fraction of travel that counts as "moved"  */
#endif
#ifndef WHAMMY_CATCH
#define WHAMMY_CATCH        1         /* after changing target, ignore the bar until it   */
#endif                                /* reaches the parameter's current value (no jump)  */
#ifndef WHAMMY_CATCH_TOL
#define WHAMMY_CATCH_TOL    0.03f     /* "reaches" = within this fraction of the range    */
#endif

/* Start the ADC (calibration + circular DMA).  Call after the ADC/DMA init. */
bool     whammy_start(void);

/* Choose which effect the bar controls (E_WAH, E_DISTORTION, ...). */
void     whammy_set_target(effect e);
effect   whammy_get_target(void);

/* Call once per audio block, before apply_effect_chain().  Cheap (no HAL calls). */
void     whammy_update(effect_pair *chain, uint8_t chain_length);

/* Calibration / diagnostics. */
void     whammy_set_range(uint16_t raw_at_rest, uint16_t raw_at_full);
uint16_t whammy_raw(void);         /* averaged raw reading (read this to find the end points) */
float    whammy_position(void);    /* filtered position 0..1 */

#endif /* WHAMMY_H */
