/**
 * tlv320aic3204.c
 *
 * Init sequence follows TI SLAA557 chapter 4 (example setups 4.0.1 and 4.0.4),
 * with the codec PLL bypassed: MCLK = 12.288 MHz (256 x fs) comes from the STM32 I2S2_MCK.
 *
 * Clock tree (PLL bypassed, CODEC_CLKIN = MCLK = 12.288 MHz from the STM32):
 *   DAC_CLK     = MCLK / NDAC(1)                       = 12.288 MHz
 *   DAC_MOD_CLK = DAC_CLK / MDAC(2)                    =  6.144 MHz
 *   DAC_FS      = DAC_MOD_CLK / DOSR(128)              = 48 kHz
 *   ADC_CLK     = MCLK / NADC(1)                       = 12.288 MHz
 *   ADC_MOD_CLK = ADC_CLK / MADC(2)                    =  6.144 MHz
 *   ADC_FS      = ADC_MOD_CLK / AOSR(128)              = 48 kHz
 * BCLK and WCLK are inputs (STM32 is I2S master).
 */
#include "tlv320aic3204.h"

#if AIC3204_MCLK_HZ != 12288000u
#error "The dividers in aic3204_init() assume MCLK = 12.288 MHz (256 x 48 kHz)."
#endif

#if   AIC3204_IN2L_RIN_KOHM == 10
#define AIC3204_RIN_CODE 1u
#elif AIC3204_IN2L_RIN_KOHM == 20
#define AIC3204_RIN_CODE 2u
#elif AIC3204_IN2L_RIN_KOHM == 40
#define AIC3204_RIN_CODE 3u
#else
#error "AIC3204_IN2L_RIN_KOHM must be 10, 20 or 40"
#endif

#define AIC3204_I2C_TIMEOUT_MS      100u

/* Cached state */
static uint8_t s_page = 0xFFu;                 /* unknown until first write            */
static uint8_t s_hp_gain_code = 0u;            /* HPL / HPR gain, 6-bit two's complement */
static uint8_t s_lo_gain_code = 0u;            /* LOL gain, 6-bit two's complement       */
static bool    s_hp_muted = false;
static bool    s_lo_muted = false;

/* ------------------------------------------------------------------------ */
/*  Low-level access                                                          */
/* ------------------------------------------------------------------------ */
static bool set_page(uint8_t page)
{
    if (page == s_page) return true;
    uint8_t v = page;
    if (HAL_I2C_Mem_Write(&AIC3204_I2C_HANDLE, AIC3204_I2C_ADDR, AIC3204_PAGE_SELECT,
                          I2C_MEMADD_SIZE_8BIT, &v, 1, AIC3204_I2C_TIMEOUT_MS) != HAL_OK) {
        s_page = 0xFFu;
        return false;
    }
    s_page = page;
    return true;
}

bool aic3204_write(uint16_t reg, uint8_t value)
{
    if (!set_page(AIC3204_REG_PAGE(reg))) return false;
    return HAL_I2C_Mem_Write(&AIC3204_I2C_HANDLE, AIC3204_I2C_ADDR, AIC3204_REG_ADDR(reg),
                             I2C_MEMADD_SIZE_8BIT, &value, 1, AIC3204_I2C_TIMEOUT_MS) == HAL_OK;
}

bool aic3204_read(uint16_t reg, uint8_t *value)
{
    if (!set_page(AIC3204_REG_PAGE(reg))) return false;
    return HAL_I2C_Mem_Read(&AIC3204_I2C_HANDLE, AIC3204_I2C_ADDR, AIC3204_REG_ADDR(reg),
                            I2C_MEMADD_SIZE_8BIT, value, 1, AIC3204_I2C_TIMEOUT_MS) == HAL_OK;
}

__weak void aic3204_hw_reset(void)
{
    /* Pulse the RESET pin low for > 10 ns here if it is wired to a GPIO.
     * SLAA557 section 3.1 asks for a hardware reset after power-up. */
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_RESET);
	HAL_Delay(2);
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_SET);
	HAL_Delay(5);
}

#define W(reg, val) do { if (!aic3204_write((reg), (uint8_t)(val))) return false; } while (0)

/* ------------------------------------------------------------------------ */
/*  Initialisation                                                            */
/* ------------------------------------------------------------------------ */
bool aic3204_init(void)
{
    /* ---- Reset ------------------------------------------------------- */
    aic3204_hw_reset();
    s_page = 0xFFu;
    W(AIC3204_P0_SW_RESET, AIC3204_SW_RESET);
    s_page = 0u;                                /* page register resets to 0   */
    HAL_Delay(10);                              /* startup lockout is < 1 ms   */

    /* ---- Clocking: MCLK 12.288 MHz from MCU -> 48 kHz ---------------------- */
    /* Low PLL range  PLL input = MCLK, CODEC_CLKIN = MCLK. */
    W(AIC3204_P0_CLK_MUX1, AIC3204_CLK_PLLIN_MCLK | AIC3204_CLK_CODECIN_MCLK); /* 0x00, PLL unused */

    /* DAC clocks: NDAC = 1, MDAC = 2, DOSR = 128 */
    W(AIC3204_P0_NDAC, AIC3204_DIV(1));
    W(AIC3204_P0_MDAC, AIC3204_DIV(2));
    W(AIC3204_P0_DOSR_MSB, 0x00);
    W(AIC3204_P0_DOSR_LSB, 128);
    /* ADC clocks: NADC = 1, MADC = 2, AOSR = 128 */
    W(AIC3204_P0_NADC, AIC3204_DIV(1));
    W(AIC3204_P0_MADC, AIC3204_DIV(2));
    W(AIC3204_P0_AOSR, 128);

    /* ---- Audio interface: I2S, 16-bit -------------------------------- */
#if AIC3204_I2S_CODEC_MASTER
    W(AIC3204_P0_IFACE1, AIC3204_IF_I2S | AIC3204_IF_WL_16 |
                         AIC3204_IF_BCLK_OUT | AIC3204_IF_WCLK_OUT);
    /* BCLK = DAC_MOD_CLK / N. WCLK defaults to the generated DAC_FS (P0_R33). */
    W(AIC3204_P0_IFACE3, AIC3204_BDIV_CLKIN_DAC_MOD_CLK);
    W(AIC3204_P0_BCLK_N, AIC3204_BCLK_N_POWER_UP |
                         ((AIC3204_BCLK_DIV == 128u) ? 0u : (uint8_t)AIC3204_BCLK_DIV));
#else
    W(AIC3204_P0_IFACE1, AIC3204_IF_I2S | AIC3204_IF_WL_16);   /* BCLK, WCLK = inputs */
#endif

    /* ---- Signal processing blocks ------------------------------------ */
    W(AIC3204_P0_DAC_PRB, 0x01);                /* PRB_P1: stereo, filter A     */
    W(AIC3204_P0_ADC_PRB, 0x01);                /* PRB_R1: stereo, filter A, AOSR 128 */

    /* ---- Page 1: analog power and references ------------------------- */
    W(AIC3204_P1_POWER_CFG, AIC3204_P1R1_CRUDE_AVDD_OFF);
#if AIC3204_SUPPLY_INTERNAL_LDO
    W(AIC3204_P1_LDO_CTRL, AIC3204_LDO_AVDD_ON);    /* AVDD LDO on, analog blocks enabled */
#else
    W(AIC3204_P1_LDO_CTRL, 0x00);                   /* external AVDD, analog blocks enabled */
#endif
    W(AIC3204_P1_REF_POWERUP, AIC3204_REF_40MS);    /* reference charges in 40 ms   */
    W(AIC3204_P1_HP_STARTUP, 0x25);                 /* soft step 0 ms, slow ramp 5 time constants, 6k (TI example) */
#if AIC3204_COMMON_MODE_0V75
    W(AIC3204_P1_COMMON_MODE, AIC3204_CM_0V75);     /* chip CM 0.75 V, HP CM = chip CM */
#else
    W(AIC3204_P1_COMMON_MODE, 0x00);                /* chip CM 0.9 V                */
#endif

    /* ---- Input: IN2_L single-ended -> left MICPGA -> left ADC -------- */
    W(AIC3204_P1_INPUT_CHARGE, 0x31);               /* analog input power-up time 3.1 ms */
    W(AIC3204_P1_ADC_PTM, 0x00);                    /* PTM_R4 (default)             */
    W(AIC3204_P1_LMICPGA_P, AIC3204_LMICP_IN2L(AIC3204_RIN_CODE));   /* IN2_L -> PGA+ */
    W(AIC3204_P1_LMICPGA_N, AIC3204_LMICN_CM1L(AIC3204_RIN_CODE));   /* common mode -> PGA- (single-ended) */
    /* Weakly bias the unused inputs to common mode to reduce pickup. */
    W(AIC3204_P1_FLOAT_INPUT, AIC3204_FLOAT_IN1L | AIC3204_FLOAT_IN1R |
                              AIC3204_FLOAT_IN2R | AIC3204_FLOAT_IN3L | AIC3204_FLOAT_IN3R);
    W(AIC3204_P1_LMICPGA_VOL, AIC3204_MICPGA_GAIN_ENABLE | (AIC3204_INPUT_PGA_HALF_DB & 0x7Fu));

    /* ---- Output: left DAC -> HPL and LOL, right DAC -> HPR (class AB) ---- */
    W(AIC3204_P1_PLAYBACK_CFG1, 0x00);              /* left DAC: class AB, PTM_P3/P4 */
    W(AIC3204_P1_PLAYBACK_CFG2, 0x00);
    W(AIC3204_P1_HPL_ROUTE, AIC3204_ROUTE_LDAC);
    W(AIC3204_P1_LOL_ROUTE, AIC3204_ROUTE_LDAC);
#if AIC3204_HP_STEREO
    W(AIC3204_P1_HPR_ROUTE, AIC3204_ROUTE_RDAC);
#endif
    s_hp_gain_code = (uint8_t)(AIC3204_HP_GAIN_DB) & 0x3Fu;
    s_lo_gain_code = (uint8_t)(AIC3204_LO_GAIN_DB) & 0x3Fu;
    W(AIC3204_P1_HPL_GAIN, s_hp_gain_code);         /* unmuted                      */
#if AIC3204_HP_STEREO
    W(AIC3204_P1_HPR_GAIN, s_hp_gain_code);
#endif
    W(AIC3204_P1_LOL_GAIN, s_lo_gain_code);
    s_hp_muted = false;
    s_lo_muted = false;
    W(AIC3204_P1_OUT_DRV_PWR, AIC3204_OUT_HPL | AIC3204_OUT_LOL
#if AIC3204_HP_STEREO
                              | AIC3204_OUT_HPR
#endif
     );

    /* Wait for the HPL, HPR and LOL gain soft-stepping (P1_R63 flags) before the DAC runs. */
    {
        const uint8_t want = AIC3204_FLAG_HPL_GAIN | AIC3204_FLAG_LOL_GAIN
#if AIC3204_HP_STEREO
                           | AIC3204_FLAG_HPR_GAIN
#endif
            ;
        uint32_t t0 = HAL_GetTick();
        uint8_t flags = 0;
        do {
            if (!aic3204_read(AIC3204_P1_DAC_GAIN_FLAG, &flags)) return false;
            if ((flags & want) == want) break;
            HAL_Delay(20);
        } while ((HAL_GetTick() - t0) < AIC3204_SOFTSTEP_TIMEOUT_MS);
        /* On timeout we continue anyway; soft-stepping time depends on the board's
         * headphone coupling capacitor. */
    }

    /* ---- Page 0: power up converters, unmute ------------------------- */
    /* Left ADC only; right ADC stays off. */
    W(AIC3204_P0_ADC_SETUP,     AIC3204_ADC_LEFT_POWER);
    W(AIC3204_P0_ADC_FINE_GAIN, AIC3204_ADC_MUTE_R);          /* left unmuted, right muted */
    W(AIC3204_P0_ADC_VOL_L,     0x00);                         /* 0 dB                      */

    /* Left DAC from the left I2S slot; right DAC (stereo headphones) from the right slot. */
#if AIC3204_HP_STEREO
    W(AIC3204_P0_DAC_SETUP1, AIC3204_DAC_LEFT_POWER | AIC3204_DAC_RIGHT_POWER |
                             AIC3204_DAC_L_DATA_LEFT | AIC3204_DAC_R_DATA_RIGHT);
    W(AIC3204_P0_DAC_VOL_L,  0x00);                            /* 0 dB                      */
    W(AIC3204_P0_DAC_VOL_R,  0x00);
    W(AIC3204_P0_DAC_SETUP2, 0x00);                            /* both unmuted              */
#else
    W(AIC3204_P0_DAC_SETUP1, AIC3204_DAC_LEFT_POWER | AIC3204_DAC_L_DATA_LEFT |
                             AIC3204_DAC_R_DATA_RIGHT);       /* right DAC stays powered down */
    W(AIC3204_P0_DAC_VOL_L,  0x00);                            /* 0 dB                      */
    W(AIC3204_P0_DAC_SETUP2, AIC3204_DAC_MUTE_R);             /* left unmuted, right muted */
#endif

    return true;
}

/* ------------------------------------------------------------------------ */
/*  Runtime controls                                                          */
/* ------------------------------------------------------------------------ */
bool aic3204_set_input_gain(uint8_t half_db)
{
    if (half_db > 95u) half_db = 95u;
    return aic3204_write(AIC3204_P1_LMICPGA_VOL, AIC3204_MICPGA_GAIN_ENABLE | half_db);
}

bool aic3204_set_adc_volume(int8_t half_db)
{
    if (half_db < -24) half_db = -24;
    if (half_db >  40) half_db =  40;
    return aic3204_write(AIC3204_P0_ADC_VOL_L, (uint8_t)half_db & 0x7Fu);
}

bool aic3204_set_dac_volume(int8_t half_db)
{
    if (half_db < -127) half_db = -127;
    if (half_db >   48) half_db =   48;
    if (!aic3204_write(AIC3204_P0_DAC_VOL_L, (uint8_t)half_db)) return false;
#if AIC3204_HP_STEREO
    return aic3204_write(AIC3204_P0_DAC_VOL_R, (uint8_t)half_db);
#else
    return true;
#endif
}

static uint8_t gain_code(int8_t db)
{
    if (db <  -6) db =  -6;
    if (db >  29) db =  29;
    return (uint8_t)db & 0x3Fu;
}

static bool write_hp_gain(void)
{
    uint8_t v = (s_hp_muted ? AIC3204_DRV_MUTE : 0u) | s_hp_gain_code;
    if (!aic3204_write(AIC3204_P1_HPL_GAIN, v)) return false;
#if AIC3204_HP_STEREO
    if (!aic3204_write(AIC3204_P1_HPR_GAIN, v)) return false;
#endif
    return true;
}

static bool write_lo_gain(void)
{
    return aic3204_write(AIC3204_P1_LOL_GAIN, (s_lo_muted ? AIC3204_DRV_MUTE : 0u) | s_lo_gain_code);
}

bool aic3204_set_headphone_gain(int8_t db)
{
    s_hp_gain_code = gain_code(db);
    return write_hp_gain();
}

bool aic3204_set_lineout_gain(int8_t db)
{
    s_lo_gain_code = gain_code(db);
    return write_lo_gain();
}

bool aic3204_set_output_gain(int8_t db)
{
    s_hp_gain_code = s_lo_gain_code = gain_code(db);
    return write_hp_gain() && write_lo_gain();
}

bool aic3204_mute_input(bool mute)
{
    return aic3204_write(AIC3204_P0_ADC_FINE_GAIN,
                         (mute ? AIC3204_ADC_MUTE_L : 0u) | AIC3204_ADC_MUTE_R);
}

bool aic3204_mute_dac(bool mute)
{
#if AIC3204_HP_STEREO
    return aic3204_write(AIC3204_P0_DAC_SETUP2,
                         mute ? (AIC3204_DAC_MUTE_L | AIC3204_DAC_MUTE_R) : 0u);
#else
    return aic3204_write(AIC3204_P0_DAC_SETUP2,
                         (mute ? AIC3204_DAC_MUTE_L : 0u) | AIC3204_DAC_MUTE_R);
#endif
}

bool aic3204_mute_headphones(bool mute)
{
    s_hp_muted = mute;
    return write_hp_gain();
}

bool aic3204_mute_lineout(bool mute)
{
    s_lo_muted = mute;
    return write_lo_gain();
}
