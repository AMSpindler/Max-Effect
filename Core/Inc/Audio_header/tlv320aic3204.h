/**
 * tlv320aic3204.h
 *
 * Register map and driver API for the TI TLV320AIC3204 stereo audio codec
 * (STM32 HAL, I2C control, I2S audio).
 *
 * Source: TI SLAA557 "TLV320AIC3204 Application Reference Guide" (Nov 2012).
 * Covers the control pages 0 and 1. The DSP coefficient pages (8, 9, 12, 13, ...)
 * are not included.
 *
 * Configuration implemented by aic3204_init():
 *   - MCLK 12.288 MHz from MCU -> 48 kHz ADC and DAC
 *   - Input : IN2_L, single-ended, into the LEFT MICPGA / LEFT ADC
 *   - Output: LEFT DAC -> HPL and LOL (line out); RIGHT DAC -> HPR (both headphone
 *             ears, AIC3204_HP_STEREO = 1).  Headphone and line-out gains are separate.
 *   - I2S, 16-bit, MCU is I2S master by default
 */
#ifndef TLV320AIC3204_H
#define TLV320AIC3204_H

#include <stdint.h>
#include <stdbool.h>
#include "main.h"              /* pulls in the STM32 HAL */

/* ========================================================================== */
/*  User configuration (override with -D or by defining before this header)   */
/* ========================================================================== */

/* I2C handle used for control (CubeMX name). */
#ifndef AIC3204_I2C_HANDLE
#define AIC3204_I2C_HANDLE          hi2c1
#endif
extern I2C_HandleTypeDef AIC3204_I2C_HANDLE;

/* 7-bit I2C address is 0b0011000 (0x18). HAL wants the 8-bit form. */
#define AIC3204_I2C_ADDR_7BIT       0x18u
#define AIC3204_I2C_ADDR            (AIC3204_I2C_ADDR_7BIT << 1)

/* MCLK frequency = 256 x fs, supplied by the STM32 (I2S2_MCK on PC6). The codec PLL
 * is bypassed; aic3204_init() derives 48 kHz with NDAC/NADC=1, MDAC/MADC=2, DOSR/AOSR=128.
 * The I2S peripheral must be running (MCK present) before aic3204_init() is called. */
#ifndef AIC3204_MCLK_HZ
#define AIC3204_MCLK_HZ             12288000u
#endif

/* Power supply:
 *   1 = single 3.3 V rail on LDOIN, internal AVDD LDO used (DVDD LDO is selected
 *       by the LDO_SELECT pin, which is a hardware strap, not a register).
 *   0 = external 1.8 V AVDD and DVDD (the TI example setups).               */
#ifndef AIC3204_SUPPLY_INTERNAL_LDO
#define AIC3204_SUPPLY_INTERNAL_LDO 1
#endif

/* Chip common mode: 0.75 V is required when AVDD < 1.8 V (the internal LDO
 * gives about 1.72 V), 0.9 V gives the most swing with a 1.8 V supply.      */
#ifndef AIC3204_COMMON_MODE_0V75
#define AIC3204_COMMON_MODE_0V75    AIC3204_SUPPLY_INTERNAL_LDO
#endif

/* I2S role. 0 = MCU drives MCK, BCLK and WCLK (this board). 1 = codec drives
 * BCLK and WCLK.                                                            */
#ifndef AIC3204_I2S_CODEC_MASTER
#define AIC3204_I2S_CODEC_MASTER    0
#endif

/* Master mode only. BCLK = DAC_MOD_CLK (6.144 MHz) / AIC3204_BCLK_DIV.
 *   4 -> 1.536 MHz = 32 x fs  (16-bit data, 2 slots, 32 BCLK per frame)
 *   2 -> 3.072 MHz = 64 x fs  (32-bit slots, e.g. STM32 SAI "16 Bits Extended") */
#ifndef AIC3204_BCLK_DIV
#define AIC3204_BCLK_DIV            4u
#endif

/* IN2_L series input resistance: 10, 20 or 40 (kohm). With the PGA at 0 dB the
 * channel gain is 0 dB (10k), -6 dB (20k) or -12 dB (40k).                  */
#ifndef AIC3204_IN2L_RIN_KOHM
#define AIC3204_IN2L_RIN_KOHM       10
#endif

/* Input PGA gain at start-up in 0.5 dB steps (0..95 = 0..47.5 dB). */
#ifndef AIC3204_INPUT_PGA_HALF_DB
#define AIC3204_INPUT_PGA_HALF_DB   0u
#endif

/* Default driver gain at start-up in dB (-6..+29), used for both outputs below. */
#ifndef AIC3204_OUTPUT_GAIN_DB
#define AIC3204_OUTPUT_GAIN_DB      0
#endif

/* Headphone driver gain (HPL, HPR) and line-out driver gain (LOL) at start-up, dB. */
#ifndef AIC3204_HP_GAIN_DB
#define AIC3204_HP_GAIN_DB          AIC3204_OUTPUT_GAIN_DB
#endif
#ifndef AIC3204_LO_GAIN_DB
#define AIC3204_LO_GAIN_DB          AIC3204_OUTPUT_GAIN_DB
#endif

/* 1 = headphones are driven in stereo: right DAC -> HPR as well as left DAC -> HPL
 * (the right I2S slot must carry the audio; the pedal sends the same signal on both).
 * 0 = old behaviour: left DAC only, HPR off (left ear only). */
#ifndef AIC3204_HP_STEREO
#define AIC3204_HP_STEREO           1
#endif
/* How long to wait for the headphone soft-stepping to finish (ms). */
#ifndef AIC3204_SOFTSTEP_TIMEOUT_MS
#define AIC3204_SOFTSTEP_TIMEOUT_MS 3000u
#endif

/* ========================================================================== */
/*  Register addresses. AIC3204_REG(page, address) -> 16-bit "paged" address   */
/* ========================================================================== */
#define AIC3204_REG(page, addr)     ((uint16_t)((((uint16_t)(page)) << 8) | (addr)))
#define AIC3204_REG_PAGE(r)         ((uint8_t)((r) >> 8))
#define AIC3204_REG_ADDR(r)         ((uint8_t)((r) & 0xFFu))

/* Register 0 of every page selects the page. */
#define AIC3204_PAGE_SELECT         0x00u

/* ---- Page 0 ---------------------------------------------------------- */
#define AIC3204_P0_SW_RESET         AIC3204_REG(0, 0x01)   /* D0 = 1: reset              */
#define AIC3204_P0_CLK_MUX1         AIC3204_REG(0, 0x04)   /* PLL range, PLL in, CODEC_CLKIN */
#define AIC3204_P0_PLL_PR           AIC3204_REG(0, 0x05)   /* PLL power, P, R            */
#define AIC3204_P0_PLL_J            AIC3204_REG(0, 0x06)
#define AIC3204_P0_PLL_D_MSB        AIC3204_REG(0, 0x07)   /* write MSB then LSB at once */
#define AIC3204_P0_PLL_D_LSB        AIC3204_REG(0, 0x08)
#define AIC3204_P0_NDAC             AIC3204_REG(0, 0x0B)
#define AIC3204_P0_MDAC             AIC3204_REG(0, 0x0C)
#define AIC3204_P0_DOSR_MSB         AIC3204_REG(0, 0x0D)
#define AIC3204_P0_DOSR_LSB         AIC3204_REG(0, 0x0E)
#define AIC3204_P0_NADC             AIC3204_REG(0, 0x12)
#define AIC3204_P0_MADC             AIC3204_REG(0, 0x13)
#define AIC3204_P0_AOSR             AIC3204_REG(0, 0x14)
#define AIC3204_P0_CLK_MUX2         AIC3204_REG(0, 0x19)   /* CDIV_CLKIN                 */
#define AIC3204_P0_CLKOUT_M         AIC3204_REG(0, 0x1A)
#define AIC3204_P0_IFACE1           AIC3204_REG(0, 0x1B)   /* format, word length, BCLK/WCLK dir */
#define AIC3204_P0_DATA_OFFSET      AIC3204_REG(0, 0x1C)
#define AIC3204_P0_IFACE3           AIC3204_REG(0, 0x1D)   /* loopback, BDIV_CLKIN mux   */
#define AIC3204_P0_BCLK_N           AIC3204_REG(0, 0x1E)
#define AIC3204_P0_IFACE_SEC        AIC3204_REG(0, 0x1F)
#define AIC3204_P0_IFACE5           AIC3204_REG(0, 0x20)
#define AIC3204_P0_IFACE6           AIC3204_REG(0, 0x21)   /* BCLK/WCLK output source    */
#define AIC3204_P0_DIG_IF_MISC      AIC3204_REG(0, 0x22)
#define AIC3204_P0_ADC_FLAG         AIC3204_REG(0, 0x24)
#define AIC3204_P0_DAC_FLAG1        AIC3204_REG(0, 0x25)
#define AIC3204_P0_DAC_FLAG2        AIC3204_REG(0, 0x26)
#define AIC3204_P0_STICKY1          AIC3204_REG(0, 0x2A)
#define AIC3204_P0_INT_FLAG1        AIC3204_REG(0, 0x2B)
#define AIC3204_P0_STICKY2          AIC3204_REG(0, 0x2C)
#define AIC3204_P0_STICKY3          AIC3204_REG(0, 0x2D)
#define AIC3204_P0_INT_FLAG2        AIC3204_REG(0, 0x2E)
#define AIC3204_P0_INT_FLAG3        AIC3204_REG(0, 0x2F)
#define AIC3204_P0_INT1_CTRL        AIC3204_REG(0, 0x30)
#define AIC3204_P0_INT2_CTRL        AIC3204_REG(0, 0x31)
#define AIC3204_P0_GPIO_MFP5        AIC3204_REG(0, 0x34)
#define AIC3204_P0_DOUT_MFP2        AIC3204_REG(0, 0x35)
#define AIC3204_P0_DIN_MFP1         AIC3204_REG(0, 0x36)
#define AIC3204_P0_MISO_MFP4        AIC3204_REG(0, 0x37)
#define AIC3204_P0_SCLK_MFP3        AIC3204_REG(0, 0x38)
#define AIC3204_P0_DAC_PRB          AIC3204_REG(0, 0x3C)   /* playback processing block  */
#define AIC3204_P0_ADC_PRB          AIC3204_REG(0, 0x3D)   /* record processing block    */
#define AIC3204_P0_DAC_SETUP1       AIC3204_REG(0, 0x3F)   /* DAC power and data path    */
#define AIC3204_P0_DAC_SETUP2       AIC3204_REG(0, 0x40)   /* DAC mute, master volume    */
#define AIC3204_P0_DAC_VOL_L        AIC3204_REG(0, 0x41)
#define AIC3204_P0_DAC_VOL_R        AIC3204_REG(0, 0x42)
#define AIC3204_P0_HEADSET_DET      AIC3204_REG(0, 0x43)
#define AIC3204_P0_DRC1             AIC3204_REG(0, 0x44)
#define AIC3204_P0_DRC2             AIC3204_REG(0, 0x45)
#define AIC3204_P0_DRC3             AIC3204_REG(0, 0x46)
#define AIC3204_P0_BEEP1            AIC3204_REG(0, 0x47)
#define AIC3204_P0_BEEP2            AIC3204_REG(0, 0x48)
#define AIC3204_P0_BEEP3            AIC3204_REG(0, 0x49)
#define AIC3204_P0_BEEP4            AIC3204_REG(0, 0x4A)
#define AIC3204_P0_BEEP5            AIC3204_REG(0, 0x4B)
#define AIC3204_P0_BEEP6            AIC3204_REG(0, 0x4C)
#define AIC3204_P0_BEEP7            AIC3204_REG(0, 0x4D)
#define AIC3204_P0_BEEP8            AIC3204_REG(0, 0x4E)
#define AIC3204_P0_BEEP9            AIC3204_REG(0, 0x4F)
#define AIC3204_P0_ADC_SETUP        AIC3204_REG(0, 0x51)   /* ADC power, digital mic     */
#define AIC3204_P0_ADC_FINE_GAIN    AIC3204_REG(0, 0x52)   /* ADC mute, fine gain        */
#define AIC3204_P0_ADC_VOL_L        AIC3204_REG(0, 0x53)
#define AIC3204_P0_ADC_VOL_R        AIC3204_REG(0, 0x54)
#define AIC3204_P0_ADC_PHASE        AIC3204_REG(0, 0x55)
#define AIC3204_P0_AGC_L1           AIC3204_REG(0, 0x56)
#define AIC3204_P0_AGC_L2           AIC3204_REG(0, 0x57)
#define AIC3204_P0_AGC_L3           AIC3204_REG(0, 0x58)
#define AIC3204_P0_AGC_L4           AIC3204_REG(0, 0x59)
#define AIC3204_P0_AGC_L5           AIC3204_REG(0, 0x5A)
#define AIC3204_P0_AGC_L6           AIC3204_REG(0, 0x5B)
#define AIC3204_P0_AGC_L7           AIC3204_REG(0, 0x5C)
#define AIC3204_P0_AGC_L8           AIC3204_REG(0, 0x5D)
#define AIC3204_P0_AGC_R1           AIC3204_REG(0, 0x5E)
#define AIC3204_P0_AGC_R2           AIC3204_REG(0, 0x5F)
#define AIC3204_P0_AGC_R3           AIC3204_REG(0, 0x60)
#define AIC3204_P0_AGC_R4           AIC3204_REG(0, 0x61)
#define AIC3204_P0_AGC_R5           AIC3204_REG(0, 0x62)
#define AIC3204_P0_AGC_R6           AIC3204_REG(0, 0x63)
#define AIC3204_P0_AGC_R7           AIC3204_REG(0, 0x64)
#define AIC3204_P0_AGC_R8           AIC3204_REG(0, 0x65)
#define AIC3204_P0_DC_MEAS1         AIC3204_REG(0, 0x66)
#define AIC3204_P0_DC_MEAS2         AIC3204_REG(0, 0x67)

/* ---- Page 1 ---------------------------------------------------------- */
#define AIC3204_P1_POWER_CFG        AIC3204_REG(1, 0x01)   /* crude AVDD on/off          */
#define AIC3204_P1_LDO_CTRL         AIC3204_REG(1, 0x02)   /* AVDD LDO, analog power     */
#define AIC3204_P1_PLAYBACK_CFG1    AIC3204_REG(1, 0x03)   /* left DAC: class AB/D, PTM  */
#define AIC3204_P1_PLAYBACK_CFG2    AIC3204_REG(1, 0x04)   /* right DAC: class AB/D, PTM */
#define AIC3204_P1_OUT_DRV_PWR      AIC3204_REG(1, 0x09)   /* HPL, HPR, LOL, LOR, MAL, MAR */
#define AIC3204_P1_COMMON_MODE      AIC3204_REG(1, 0x0A)
#define AIC3204_P1_OVERCURRENT      AIC3204_REG(1, 0x0B)
#define AIC3204_P1_HPL_ROUTE        AIC3204_REG(1, 0x0C)
#define AIC3204_P1_HPR_ROUTE        AIC3204_REG(1, 0x0D)
#define AIC3204_P1_LOL_ROUTE        AIC3204_REG(1, 0x0E)
#define AIC3204_P1_LOR_ROUTE        AIC3204_REG(1, 0x0F)
#define AIC3204_P1_HPL_GAIN         AIC3204_REG(1, 0x10)
#define AIC3204_P1_HPR_GAIN         AIC3204_REG(1, 0x11)
#define AIC3204_P1_LOL_GAIN         AIC3204_REG(1, 0x12)
#define AIC3204_P1_LOR_GAIN         AIC3204_REG(1, 0x13)
#define AIC3204_P1_HP_STARTUP       AIC3204_REG(1, 0x14)   /* pop-reduction timing       */
#define AIC3204_P1_IN1L_HPL_VOL     AIC3204_REG(1, 0x16)
#define AIC3204_P1_IN1R_HPR_VOL     AIC3204_REG(1, 0x17)
#define AIC3204_P1_MAL_VOL          AIC3204_REG(1, 0x18)
#define AIC3204_P1_MAR_VOL          AIC3204_REG(1, 0x19)
#define AIC3204_P1_MICBIAS          AIC3204_REG(1, 0x33)
#define AIC3204_P1_LMICPGA_P        AIC3204_REG(1, 0x34)   /* left PGA positive routing  */
#define AIC3204_P1_LMICPGA_N        AIC3204_REG(1, 0x36)   /* left PGA negative routing  */
#define AIC3204_P1_RMICPGA_P        AIC3204_REG(1, 0x37)
#define AIC3204_P1_RMICPGA_N        AIC3204_REG(1, 0x39)
#define AIC3204_P1_FLOAT_INPUT      AIC3204_REG(1, 0x3A)
#define AIC3204_P1_LMICPGA_VOL      AIC3204_REG(1, 0x3B)
#define AIC3204_P1_RMICPGA_VOL      AIC3204_REG(1, 0x3C)
#define AIC3204_P1_ADC_PTM          AIC3204_REG(1, 0x3D)
#define AIC3204_P1_ADC_VOL_FLAG     AIC3204_REG(1, 0x3E)
#define AIC3204_P1_DAC_GAIN_FLAG    AIC3204_REG(1, 0x3F)   /* read-only soft-step flags  */
#define AIC3204_P1_INPUT_CHARGE     AIC3204_REG(1, 0x47)   /* analog input power-up time */
#define AIC3204_P1_REF_POWERUP      AIC3204_REG(1, 0x7B)

/* ========================================================================== */
/*  Bit fields for the registers used by aic3204_init()                        */
/* ========================================================================== */

/* P0_R1 */
#define AIC3204_SW_RESET            0x01u

/* P0_R4: clock multiplexers */
#define AIC3204_CLK_PLL_RANGE_HIGH  0x40u   /* 0 = low range (80..132 MHz PLL_CLK) */
#define AIC3204_CLK_PLLIN_MCLK      0x00u
#define AIC3204_CLK_CODECIN_MCLK    0x00u
#define AIC3204_CLK_CODECIN_PLL     0x03u

/* P0_R5: PLL power, P, R.  P = 1..8 (8 is encoded as 0), R = 1..4 */
#define AIC3204_PLL_POWER_UP        0x80u
#define AIC3204_PLL_P(p)            ((uint8_t)((((p) == 8) ? 0u : (uint8_t)(p)) << 4))
#define AIC3204_PLL_R(r)            ((uint8_t)(r))

/* P0_R11/12/18/19: NDAC, MDAC, NADC, MADC.  Value 1..128 (128 encoded as 0) */
#define AIC3204_DIV_POWER_UP        0x80u
#define AIC3204_DIV(n)              ((uint8_t)(AIC3204_DIV_POWER_UP | (((n) == 128) ? 0u : (uint8_t)(n))))

/* P0_R27: audio interface */
#define AIC3204_IF_I2S              0x00u
#define AIC3204_IF_DSP              0x40u
#define AIC3204_IF_RJF              0x80u
#define AIC3204_IF_LJF              0xC0u
#define AIC3204_IF_WL_16            0x00u
#define AIC3204_IF_WL_20            0x10u
#define AIC3204_IF_WL_24            0x20u
#define AIC3204_IF_WL_32            0x30u
#define AIC3204_IF_BCLK_OUT         0x08u   /* BCLK is an output (codec master) */
#define AIC3204_IF_WCLK_OUT         0x04u   /* WCLK is an output (codec master) */
#define AIC3204_IF_DOUT_HIZ         0x01u

/* P0_R29: BDIV_CLKIN source (master mode) and loopback */
#define AIC3204_BDIV_CLKIN_DAC_CLK      0x00u
#define AIC3204_BDIV_CLKIN_DAC_MOD_CLK  0x01u
#define AIC3204_BDIV_CLKIN_ADC_CLK      0x02u
#define AIC3204_BDIV_CLKIN_ADC_MOD_CLK  0x03u
#define AIC3204_IF3_LOOPBACK_ADC_TO_DAC 0x10u   /* stereo ADC output -> DAC input */

/* P0_R30: BCLK N divider (1..128, 128 encoded as 0) */
#define AIC3204_BCLK_N_POWER_UP     0x80u

/* P0_R63: DAC channel setup 1 */
#define AIC3204_DAC_LEFT_POWER      0x80u
#define AIC3204_DAC_RIGHT_POWER     0x40u
#define AIC3204_DAC_L_DATA_LEFT     0x10u   /* left DAC takes left I2S slot  */
#define AIC3204_DAC_L_DATA_RIGHT    0x20u
#define AIC3204_DAC_L_DATA_MONO     0x30u
#define AIC3204_DAC_R_DATA_RIGHT    0x04u   /* right DAC takes right I2S slot */
#define AIC3204_DAC_R_DATA_LEFT     0x08u
#define AIC3204_DAC_R_DATA_MONO     0x0Cu
#define AIC3204_DAC_SOFTSTEP_OFF    0x02u

/* P0_R64: DAC channel setup 2 */
#define AIC3204_DAC_MUTE_L          0x08u
#define AIC3204_DAC_MUTE_R          0x04u

/* P0_R81: ADC channel setup */
#define AIC3204_ADC_LEFT_POWER      0x80u
#define AIC3204_ADC_RIGHT_POWER     0x40u

/* P0_R82: ADC fine gain / mute */
#define AIC3204_ADC_MUTE_L          0x80u
#define AIC3204_ADC_MUTE_R          0x08u

/* P1_R1 */
#define AIC3204_P1R1_CRUDE_AVDD_OFF 0x08u   /* disable crude AVDD (needed before AVDD LDO / ext AVDD) */

/* P1_R2: LDO control */
#define AIC3204_LDO_AVDD_ON         0x01u
#define AIC3204_LDO_ANALOG_OFF      0x08u   /* 1 = analog blocks disabled */

/* P1_R9: output driver power */
#define AIC3204_OUT_HPL             0x20u
#define AIC3204_OUT_HPR             0x10u
#define AIC3204_OUT_LOL             0x08u
#define AIC3204_OUT_LOR             0x04u
#define AIC3204_OUT_MAL             0x02u
#define AIC3204_OUT_MAR             0x01u

/* P1_R10: common mode */
#define AIC3204_CM_0V75             0x40u

/* P1_R12 (HPL), R13 (HPR), R14 (LOL) routing */
#define AIC3204_ROUTE_LDAC          0x08u   /* left DAC  -> HPL / LOL */
#define AIC3204_ROUTE_RDAC          0x08u   /* right DAC -> HPR / LOR */

/* P1_R16/R17/R18 (HPL, HPR, LOL gain) */
#define AIC3204_DRV_MUTE            0x40u

/* P1_R63 flags (read) */
#define AIC3204_FLAG_HPL_GAIN       0x80u
#define AIC3204_FLAG_HPR_GAIN       0x40u
#define AIC3204_FLAG_LOL_GAIN       0x20u

/* P1_R52: left MICPGA positive input routing (resistor codes 1/2/3 = 10k/20k/40k) */
#define AIC3204_LMICP_IN1L(rc)      ((uint8_t)((rc) << 6))
#define AIC3204_LMICP_IN2L(rc)      ((uint8_t)((rc) << 4))
#define AIC3204_LMICP_IN3L(rc)      ((uint8_t)((rc) << 2))
#define AIC3204_LMICP_IN1R(rc)      ((uint8_t)((rc) << 0))

/* P1_R54: left MICPGA negative routing: common mode via CM1L / CM2L */
#define AIC3204_LMICN_CM1L(rc)      ((uint8_t)((rc) << 6))
#define AIC3204_LMICN_IN2R(rc)      ((uint8_t)((rc) << 4))
#define AIC3204_LMICN_IN3R(rc)      ((uint8_t)((rc) << 2))
#define AIC3204_LMICN_CM2L(rc)      ((uint8_t)((rc) << 0))

/* P1_R58: weakly bias unused inputs to common mode */
#define AIC3204_FLOAT_IN1L          0x80u
#define AIC3204_FLOAT_IN1R          0x40u
#define AIC3204_FLOAT_IN2L          0x20u
#define AIC3204_FLOAT_IN2R          0x10u
#define AIC3204_FLOAT_IN3L          0x08u
#define AIC3204_FLOAT_IN3R          0x04u

/* P1_R59/R60: MICPGA volume. D7 = 1 forces 0 dB, D7 = 0 enables gain D6:0 (0.5 dB steps) */
#define AIC3204_MICPGA_GAIN_ENABLE  0x00u
#define AIC3204_MICPGA_GAIN_0DB     0x80u

/* P1_R123: reference power-up time */
#define AIC3204_REF_40MS            0x01u
#define AIC3204_REF_80MS            0x02u
#define AIC3204_REF_120MS           0x03u

/* ========================================================================== */
/*  Driver API                                                                 */
/* ========================================================================== */

/** Write one register (handles page switching). Returns false on I2C error. */
bool aic3204_write(uint16_t reg, uint8_t value);

/** Read one register (handles page switching). */
bool aic3204_read(uint16_t reg, uint8_t *value);

/** Optional: override to pulse the codec RESET pin from a GPIO (weak, does nothing). */
void aic3204_hw_reset(void);

/**
 * Full bring-up: reset, 12.288 MHz MCLK -> 48 kHz clocking, I2S, IN2_L -> ADC,
 * DAC -> HPL + LOL. Blocks for roughly 100 ms plus the headphone soft-stepping
 * time (up to AIC3204_SOFTSTEP_TIMEOUT_MS). Returns false on any I2C failure.
 * Start I2S2 (so MCK/BCLK/WS are running) BEFORE calling this: the MCU is the I2S master.
 */
bool aic3204_init(void);

/* Runtime controls. All return false on I2C failure. */
bool aic3204_set_input_gain(uint8_t half_db);   /* MICPGA, 0..95  (0.5 dB steps, 0..47.5 dB)   */
bool aic3204_set_adc_volume(int8_t half_db);    /* ADC digital, -24..+40 (-12..+20 dB)          */
bool aic3204_set_dac_volume(int8_t half_db);    /* DAC digital, -127..+48 (-63.5..+24 dB)       */
bool aic3204_set_output_gain(int8_t db);        /* headphones AND line out, -6..+29 dB          */
bool aic3204_set_headphone_gain(int8_t db);     /* HPL (and HPR), -6..+29 dB                    */
bool aic3204_set_lineout_gain(int8_t db);       /* LOL, -6..+29 dB                              */
bool aic3204_mute_input(bool mute);             /* digital mute of the left ADC                 */
bool aic3204_mute_dac(bool mute);               /* digital mute of the DAC(s), all outputs      */
bool aic3204_mute_headphones(bool mute);        /* HPL and HPR drivers                          */
bool aic3204_mute_lineout(bool mute);           /* LOL driver only                              */

#endif /* TLV320AIC3204_H */
