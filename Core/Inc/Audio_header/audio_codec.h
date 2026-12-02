/*
audio_codec.h

Audio streaming between the TLV320AIC3204 codec (I2S2, full-duplex DMA) and
the effect chain, using ping-pong (double) buffering.

  DMA half-complete / complete interrupt      (high priority, ~1 us)
      -> audio_kick(half): remember which half is ready, pend PendSV
  PendSV_Handler -> Process_audio() in main.c (lowest priority)
      -> audio_read_block()   mono-mix that RX half into effect_signal[]
      -> apply_effect_chain()
      -> audio_write_block()  copy the result to the TX half (L = R)
      -> audio_block_done()

Because the DMA interrupt preempts PendSV, no DMA event is ever missed.
There are no ring buffers and no waiting loops.  If processing takes longer
than one block (FRAMES / 48000 s = 2.67 ms) the next block arrives while the
previous one is still pending: audio_overruns is incremented and the codec
replays the old TX data for that block (a glitch).  Watch audio_overruns and
audio_max_cycles in the debugger.

Include this header from ONE .c file only (main.c): it defines the HAL
callbacks and the DMA buffers.
*/

#ifndef AUDIO_CODEC_H
#define AUDIO_CODEC_H

#include "include/fft_common.h"
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "main.h"
#include "filters.h"
#include "tlv320aic3204.h"
#include "effect_utl.h"
#include "pedal_effect.h"            /* AUDIO_BLOCK_N */

extern I2S_HandleTypeDef hi2s2;

static inline int clampi(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

#define FRAMES      64                     /* frames (L,R pairs) per half buffer */
_Static_assert(FRAMES == AUDIO_BLOCK_N, "FRAMES must equal AUDIO_BLOCK_N (pedal_effect.h)");

/* DMA buffers: [half 0][half 1], each half = FRAMES x (L,R).  These must be
 * in memory DMA1 can reach (AXI SRAM, as you already have) - not DTCM.
 * Aligned to the 32-byte D-cache line, and each half is a whole number of
 * lines, so cache maintenance on one half never touches the other. */
#define AUDIO_HALF_BYTES  (FRAMES * 2 * sizeof(int16_t))
_Static_assert(AUDIO_HALF_BYTES % 32 == 0, "FRAMES must be a multiple of 8 (D-cache line size)");
static int16_t tx_buf[FRAMES * 2 * 2] __attribute__((aligned(32)));
static int16_t rx_buf[FRAMES * 2 * 2] __attribute__((aligned(32)));

/* D-cache maintenance.  With the D-cache ON the CPU and the DMA would
 * otherwise see different data: the CPU must invalidate a buffer the DMA has
 * just filled (RX) and clean a buffer the DMA is about to send (TX).  Both are
 * harmless no-ops in effect when the D-cache is off, so they can stay in. */
#if defined(__DCACHE_PRESENT) && (__DCACHE_PRESENT == 1U)
#define AUDIO_CACHE_INVALIDATE(p, bytes)  SCB_InvalidateDCache_by_Addr((uint32_t *)(p), (int32_t)(bytes))
#define AUDIO_CACHE_CLEAN(p, bytes)       SCB_CleanDCache_by_Addr((uint32_t *)(p), (int32_t)(bytes))
#else
#define AUDIO_CACHE_INVALIDATE(p, bytes)  ((void)0)
#define AUDIO_CACHE_CLEAN(p, bytes)       ((void)0)
#endif

/* NVIC priorities (0 = highest, 15 = lowest).  PendSV runs the effects, so it
 * is the lowest; SysTick must be above it or HAL_GetTick() stops advancing
 * while a block is being processed. */
#define AUDIO_PENDSV_PRIO   15
#define AUDIO_SYSTICK_PRIO  14

static volatile int      audio_pending = -1;    /* half (0/1) waiting to be processed, -1 = none */
volatile uint32_t        audio_overruns;        /* blocks that arrived before the last one finished */
volatile uint32_t        audio_blocks;          /* blocks processed */
volatile uint32_t        audio_max_cycles;      /* worst processing time, CPU cycles (budget: FRAMES/48000*SYSCLK) */
volatile uint32_t        audio_i2s_errors;      /* HAL_I2S_ErrorCallback count */
volatile uint32_t        audio_i2s_last_err;

/* Overrun diagnostics: details of the FIRST overrun since audio_overruns was last 0.
 *   audio_overrun_block : value of audio_blocks when it happened (small = start-up)
 *   audio_overrun_age   : CPU cycles the waiting block had been pending
 *   audio_overrun_busy  : 1 = Process_audio() was running (too slow),
 *                         0 = it had not started (PendSV delayed: interrupts masked or a
 *                             long higher-priority interrupt)
 *   audio_last_cycles   : cycles of the most recently finished block */
volatile uint32_t        audio_overrun_block;
volatile uint32_t        audio_overrun_age;
volatile uint32_t        audio_overrun_busy;
volatile uint32_t        audio_last_cycles;
static volatile uint32_t audio_kick_stamp;
static volatile uint32_t audio_busy;

/*************************** I2S / DMA Streaming ********************/

static inline bool audio_start(void) {
    memset(tx_buf, 0, sizeof tx_buf);
    memset(rx_buf, 0, sizeof rx_buf);
    AUDIO_CACHE_CLEAN(tx_buf, sizeof tx_buf);       /* DMA must see the zeros */
    AUDIO_CACHE_CLEAN(rx_buf, sizeof rx_buf);
    audio_pending = -1;
    audio_overruns = audio_blocks = audio_max_cycles = 0;

    /* PendSV lowest, SysTick just above it. */
    HAL_NVIC_SetPriority(PendSV_IRQn,  AUDIO_PENDSV_PRIO,  0);
    HAL_NVIC_SetPriority(SysTick_IRQn, AUDIO_SYSTICK_PRIO, 0);

    /* Cycle counter for timing the processing. */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->LAR = 0xC5ACCE55;                 /* unlock (needed on Cortex-M7) */
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

    /* Size = number of 16-bit items in the whole circular buffer (both halves). */
    if (HAL_I2SEx_TransmitReceive_DMA(&hi2s2, (uint16_t*)tx_buf, (uint16_t*)rx_buf, FRAMES * 2 * 2) != HAL_OK) return false;
    return true;
}

/* No printf here: this runs in interrupt context. */
void HAL_I2S_ErrorCallback(I2S_HandleTypeDef *h) {
    audio_i2s_last_err = HAL_I2S_GetError(h);
    audio_i2s_errors++;
}

/* Called from the DMA interrupt: half = 0 (first half) or 1 (second half). */
static inline void audio_kick(int half) {
    uint32_t now = DWT->CYCCNT;
    if (audio_pending >= 0) {
        if (audio_overruns == 0) {
            audio_overrun_block = audio_blocks;
            audio_overrun_age   = now - audio_kick_stamp;
            audio_overrun_busy  = audio_busy;
        }
        audio_overruns++;
    }
    audio_kick_stamp = now;
    audio_pending = half;
    SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;    /* run Process_audio() at PendSV priority */
}

void HAL_I2SEx_TxRxHalfCpltCallback(I2S_HandleTypeDef *h) { (void)h; audio_kick(0); }
void HAL_I2SEx_TxRxCpltCallback    (I2S_HandleTypeDef *h) { (void)h; audio_kick(1); }

/*************************** used by Process_audio() ****************/

/* Which half is ready, or -1. */
static inline int audio_pending_half(void) { return audio_pending; }

/* RX half -> mono samples (L + R, saturated, as before). */
static inline void audio_read_block(int half, int16_t *dst) {
    audio_busy = 1;
    const int16_t *src = &rx_buf[half * FRAMES * 2];
    AUDIO_CACHE_INVALIDATE(src, AUDIO_HALF_BYTES);  /* the DMA just wrote this half */
    for (int i = 0; i < FRAMES; i++) {
        int32_t s = (int32_t)src[2*i] + (int32_t)src[2*i + 1];
        dst[i] = sat16(s);
    }
}

/* mono samples -> TX half (same sample on L and R). */
static inline void audio_write_block(int half, const int16_t *src) {
    int16_t *dst = &tx_buf[half * FRAMES * 2];
    for (int i = 0; i < FRAMES; i++) {
        dst[2*i]     = src[i];
        dst[2*i + 1] = src[i];
    }
    AUDIO_CACHE_CLEAN(dst, AUDIO_HALF_BYTES);       /* push to RAM for the DMA */
}

/* Mark the block finished.  If the DMA interrupt already queued the NEXT half
 * while we were busy (an overrun), it stays pending and PendSV runs again. */
static inline void audio_block_done(int half, uint32_t cycles) {
    if (audio_pending == half) audio_pending = -1;
    audio_busy = 0;
    audio_last_cycles = cycles;
    audio_blocks++;
    if (cycles > audio_max_cycles) audio_max_cycles = cycles;
}

static inline void _2complex(int16_t *rSig, complex_t * cSig, int n) {
    for (int i = 0; i < n; i++) {
        cSig[i] = rSig[i];
    }
}

static inline void _2real16(int16_t *rSig, complex_t * cSig, int n) {
    for (int i = 0; i < n; i++) {
        rSig[i] = sat16(creal(cSig[i]));
    }
}

#endif // AUDIO_CODEC_H
