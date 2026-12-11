/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lvgl.h"
#include "lcd.h"
#include "encoder.h"
#include "ui.h"
#include "audio_codec.h"
#include "whammy.h"
#include "ui_effects.h"
#include "ui_play.h"
#include "factory_presets.h"
#include "battery.h"
#include "preset_storage.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
 #define RELEASE
#define _DEBUG_
//#define PEDAL_EFFECTS
//#define WHAMMY_CALIBRATE
// #define SCREEN
//#define TEST_INTERNAL_SINE  // Uncomment to test DAC output with a pure 440 Hz sine wave
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;
DMA_HandleTypeDef hdma_adc1;

I2C_HandleTypeDef hi2c1;

I2S_HandleTypeDef hi2s2;
DMA_HandleTypeDef hdma_spi2_tx;
DMA_HandleTypeDef hdma_spi2_rx;

UART_HandleTypeDef hlpuart1;

SPI_HandleTypeDef hspi1;

TIM_HandleTypeDef htim2;

HCD_HandleTypeDef hhcd_USB_OTG_HS;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void PeriphCommonClock_Config(void);
static void MPU_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_SPI1_Init(void);
static void MX_TIM2_Init(void);
static void MX_ADC1_Init(void);
static void MX_I2C1_Init(void);
static void MX_I2S2_Init(void);
static void MX_LPUART1_UART_Init(void);
static void MX_USB_OTG_HS_HCD_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
//volatile uint32_t button_irq_count = 0;
int __io_putchar(int ch) {
    HAL_UART_Transmit(&hlpuart1, (uint8_t *)&ch, 1, 10);
    return ch;
}

/*  Globals  */
//static volatile uint8_t preset_save_req;   /* bit n = save preset n */
static volatile uint8_t preset_load_req;   /* bit n = load preset n */
Preset presets[NUM_PRESETS];
effect preset_whammy_targets[NUM_PRESETS];
bool preset_whammy_auto_enabled[NUM_PRESETS];
bool live_whammy_auto_enabled = false;

uint8_t chain_length = 0; // Current length of the effect chain
effect_pair effect_chain[NUM_EFFECTS];
volatile uint16_t pos = 0;

volatile bool bypass_mode = false;
int8_t active_preset_bank = -1; //-1 manual, 0-3 preset modes
int8_t active_preset_slot = -1;

volatile bool tuner_mode = false;
int16_t effect_signal[AUDIO_BLOCK_N];
complex_t tune_signal[TUNE_N];    /* static array instead of allocate_complex_array() */

void Clear_Live_Effects(void)
{
    uint32_t pm = __get_PRIMASK();
    __disable_irq();

    for (int i = 0; i < chain_length; i++)
    {
        effect_chain[i].effect_params.enable = false;
    }

    // NEW
    whammy_set_target(E_BYPASS);
    live_whammy_auto_enabled = false;

    active_preset_slot = -1;
    bypass_mode = false;

    __set_PRIMASK(pm);
}

/* Reset all 6 lever presets of a user bank to blank (the factory bank is
 * read only).  If one of them is playing, the live sound is cleared too;
 * the bank stays on.  The flash copy follows via Preset_Storage_Service. */
void Clear_Preset_Bank(uint8_t bank)
{
    if (bank >= NUM_PRESET_BANKS)
        return;

    uint8_t first = bank * NUM_LEVER_INPUTS;

    for (uint8_t i = 0; i < NUM_LEVER_INPUTS; i++)
    {
        preset_clear(presets, first + i);
        preset_whammy_targets[first + i] = E_BYPASS;
        preset_whammy_auto_enabled[first + i] = false;
    }

    if (active_preset_slot >= first &&
        active_preset_slot < first + NUM_LEVER_INPUTS)
    {
        Clear_Live_Effects();
    }
}

static void presets_init(void)
{
    // Blank user banks; the factory bank is filled below
    for (int i = 0; i < NUM_PRESET_BANKS * NUM_LEVER_INPUTS; i++)
    {
        preset_whammy_targets[i] = E_BYPASS;
        preset_whammy_auto_enabled[i] = false;

        preset_clear(presets, i);
    }

    factory_presets_init();

    // Restore the user banks saved in flash (keeps the blanks on first boot)
    if (Preset_Storage_Load())
        UI_MainMenu_Refresh();   // the UI was built before presets existed

    // Booting with a bank on: keep the (default) manual sound for bank-off
    if (active_preset_bank >= 0)
        UI_Effects_StashManual();
}

static inline void preset_request(volatile uint8_t *req, uint8_t n, uint32_t *last)
{
    uint32_t now = HAL_GetTick();
    if (now - *last < 200u) return;        /* contact bounce */
    *last = now;
    __atomic_fetch_or(req, (uint8_t)(1u << n), __ATOMIC_RELAXED);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    static uint32_t last[NUM_LEVER_INPUTS];

    if (GPIO_Pin == ENC_SW_Pin)
        Encoder_ButtonIRQ();

    else if (GPIO_Pin == QA_1_U_Pin)
        preset_request(&preset_load_req, 0, &last[0]);

    else if (GPIO_Pin == QA_1_D_Pin)
        preset_request(&preset_load_req, 1, &last[1]);

    else if (GPIO_Pin == QA_2_U_Pin)
        preset_request(&preset_load_req, 2, &last[2]);

    else if (GPIO_Pin == QA_2_D_Pin)
        preset_request(&preset_load_req, 3, &last[3]);

    else if (GPIO_Pin == QA_3_U_Pin)
        preset_request(&preset_load_req, 4, &last[4]);

    else if (GPIO_Pin == QA_3_D_Pin)
        preset_request(&preset_load_req, 5, &last[5]);
}

/* Load a saved preset slot into the live chain and play it.
 * Call from the main loop, never from an interrupt. */
static void Load_Preset_Slot(uint8_t slot)
{
    if (slot >= NUM_PRESETS)
        return;

    uint32_t pm = __get_PRIMASK();
    __disable_irq();

    chain_length = load_preset(
        presets, slot, effect_chain);

    whammy_set_target(preset_whammy_targets[slot]);
    live_whammy_auto_enabled = preset_whammy_auto_enabled[slot];

    active_preset_slot = slot;
    bypass_mode = false;

    __set_PRIMASK(pm);

    UI_Notify_PresetLoaded(slot);
}

/* Call from the main loop. */
static void preset_service(void)
{
    uint8_t requests = __atomic_exchange_n(
        &preset_load_req, 0, __ATOMIC_ACQ_REL);

    if (!requests || active_preset_bank < 0 || UI_Effects_IsPresetMode())
    {
        return;
    }

    for (uint8_t i = 0; i < NUM_LEVER_INPUTS; i++)
    {
        if (requests & (1U << i))
        {
            Load_Preset_Slot(
                active_preset_bank * NUM_LEVER_INPUTS + i);
        }
    }
}

/*  The audio worker.  NOT static: stm32h7xx_it.c calls it from PendSV_Handler.
 *    Keep it free of waiting loops, printf, HAL_Delay and display/SPI calls. */
void Process_audio(void)
{
    int half = audio_pending_half();
    if (half < 0) return;

    uint32_t t0 = DWT->CYCCNT;

    audio_read_block(half, effect_signal);
    whammy_update(effect_chain, chain_length);
    if (!bypass_mode || tuner_mode)
    {
        apply_effect_chain(
            effect_signal,
            effect_chain,
            chain_length,
            tuner_mode,
            tune_signal);
    }
    audio_write_block(half, effect_signal);

    audio_block_done(half, DWT->CYCCNT - t0);
}

#ifdef PEDAL_EFFECTS
/* Testing helper, runs in the main loop (replaces the old test block in Process_audio). */
static void pedal_test_step(void)
{
    static bool  added  = true, inc = true;
    static uint32_t last = 0;
    effect test_e = E_WAH;
    params p = { .enable = true, .settings = pedal_settings(test_e) };   /* every field initialised */

    if (!added) {

        uint32_t pm = __get_PRIMASK(); __disable_irq();
        chain_length = append_effect(test_e, p, effect_chain, chain_length);
        __set_PRIMASK(pm);
        added = true;
        return;
    }

    uint32_t now = HAL_GetTick();
    float addBy = 1, capMax = 100, capMin = 0;
	if (now - last >= 10)
	{
		last = now;
		// Bring value up and down (0-100 by 1)
		if (inc){
			if ((p.settings[0] + 1) > capMax) {
				p.settings[0] -= addBy;
				inc = false;
			}
			else p.settings[0] += addBy;
		} else  {
			if ((p.settings[0] - 1) < capMin) {
				p.settings[0] += addBy;
				inc = true;
			}
			else p.settings[0] -= addBy;
		}
	}
}
#endif
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MPU Configuration--------------------------------------------------------*/
  MPU_Config();

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
  SCB_EnableICache();
  SCB_EnableDCache();
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* Configure the peripherals common clocks */
  PeriphCommonClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_SPI1_Init();
  MX_TIM2_Init();
  MX_ADC1_Init();
  MX_I2C1_Init();
  MX_I2S2_Init();
  MX_LPUART1_UART_Init();
  MX_USB_OTG_HS_HCD_Init();
  /* USER CODE BEGIN 2 */
#ifdef RELEASE


  // Initialize LCD and LVGL
  LCD_LVGL_Init();

  // Use HAL tick for LVGL timing
  lv_tick_set_cb(HAL_GetTick);

  // Initialize existing menu
  UI_Init();

  // Initialize rotary encoder
  Encoder_Init();

  // Battery sense (ADC1 injected channel); must be before whammy_start()
  battery_init();

  pedal_effects_init();
  presets_init();
// Allow power rail and capacitor charge settling
HAL_Delay(50);
if (!audio_start()){
	  printf("DMA initialization failed!\n");
	  return -1;
  }
#ifdef _DEBUG_
HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, true); // DMA & I2S
#endif
bool codec_ok = false;
for (int retry = 0; retry < 5; retry++) {
    if (aic3204_init()) {
        codec_ok = true;
        break;
    }
    printf("\n[RETRY] Codec init failed. Retrying in 150ms (attempt %d/5)...\n", retry + 2);
    HAL_Delay(150);
}

if (!codec_ok) {
    printf("\n[FATAL] Codec initialization failed after 5 attempts!\n");
    printf("Please check physical connections:\n");
    printf("  - Power: \n");
    printf("  - I2C:   \n");
    printf("  - SAI:   \n\n");
    return -1;
}
aic3204_set_input_gain(18);   /* MICPGA, 0..95  (0.5 dB steps, 0..47.5 dB)  */
aic3204_set_adc_volume(0);    /* ADC digital, -24..+40 (-12..+20 dB)        */
aic3204_set_dac_volume(0);    /* DAC digital, -127..+48 (-63.5..+24 dB)     */
aic3204_set_headphone_gain(6);/* HPL (and HPR), -6..+29 dB                  */
aic3204_set_lineout_gain(-6); /* LOL, -6..+29 dB                            */
#ifdef _DEBUG_
HAL_GPIO_WritePin(GPIOC, GPIO_PIN_2, true); // Codec
#endif
#endif
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
/* UI / main loop: choose what the bar controls */
whammy_set_target(E_BYPASS);
/* 	  Changing the chain from the main loop / UI while audio is running.
 *    apply_effect_chain() reads effect_chain[] and chain_length in PendSV, so
 *    edit them with interrupts off for the few microseconds the edit takes:
 *
 *        uint32_t pm = __get_PRIMASK();
 *        __disable_irq();
 *        chain_length = append_effect(e, p, effect_chain, chain_length);   // or insert/remove/
 *        __set_PRIMASK(pm);                                                // toggle/load_preset
 *
 *    Changing a value inside a settings array (Wp_s[0] = 42.0f;) needs no lock:
 *    a single float store is atomic.  Settings arrays must be pc/global. */
#ifdef PEDAL_EFFECTS
	effect test_effect = E_DISTORTION;
	params test_p = {0};
	test_p.enable = true;
	if (chain_length == 0){
		test_p.settings = pedal_settings(test_effect);
		uint32_t pm = __get_PRIMASK();
		__disable_irq();
		chain_length = append_effect(test_effect,test_p,effect_chain,chain_length);
		__set_PRIMASK(pm);
	}
	if (chain_length == 1) {
		test_effect = E_REVERB;
		test_p.settings = pedal_settings(test_effect);
		uint32_t pm = __get_PRIMASK();
		__disable_irq();
		chain_length = append_effect(test_effect,test_p,effect_chain,chain_length);
		__set_PRIMASK(pm);
	}
	if (chain_length == 2){
		test_effect = E_DELAY;
		test_p.settings = pedal_settings(test_effect);
		uint32_t pm = __get_PRIMASK();
		__disable_irq();
		chain_length = append_effect(test_effect,test_p,effect_chain,chain_length);
		__set_PRIMASK(pm);
	}
	if (chain_length == 3) {
		test_effect = E_PITCH;
		test_p.settings = pedal_settings(test_effect);
		uint32_t pm = __get_PRIMASK();
		__disable_irq();
		chain_length = append_effect(test_effect,test_p,effect_chain,chain_length);
		__set_PRIMASK(pm);
	}
	if (chain_length == 4){
		test_effect = E_WAH;
		test_p.settings = pedal_settings(test_effect);
		uint32_t pm = __get_PRIMASK();
		__disable_irq();
		chain_length = append_effect(test_effect,test_p,effect_chain,chain_length);
		__set_PRIMASK(pm);
	}
#endif
	  // Initialize whammy
	  whammy_start();
	audio_overruns =0;
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	  preset_service();
	  Preset_Storage_Service();   // writes changed presets to flash
	  if (tuner_frame_ready())
				  tuner_process(tune_signal);   /* FFT + UI, never in the audio interrupt */

	  #ifdef PEDAL_EFFECTS
			  pedal_test_step();                /* see below; testing only */
	  #endif
	// Read encoder
	EncoderEvent_t event = Encoder_GetEvent();

	switch (event)
	{
		case ENCODER_CW:
			UI_Menu_Scroll(MENU_DOWN);
			break;

		case ENCODER_CCW:
			UI_Menu_Scroll(MENU_UP);
			break;

		case ENCODER_PRESSED:
			UI_Menu_Enter();
			break;

		case ENCODER_LONG_PRESS:
			UI_Menu_Back();
			break;

		default:
			break;
	}

	// Update LVGL display
	static uint32_t last_ui_tick = 0;
	uint32_t now = HAL_GetTick();

	if (now - last_ui_tick >= 20)
	{
		last_ui_tick = now;
		lv_timer_handler();
	}

#ifdef WHAMMY_CALIBRATE
	pos = whammy_raw();
#endif
	__WFI(); // = HAL_Delay(1); but less power

  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /*AXI clock gating */
  RCC->CKGAENR = 0xE003FFFF;

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI48|RCC_OSCILLATORTYPE_HSI
                              |RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSIState = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = 64;
  RCC_OscInitStruct.HSI48State = RCC_HSI48_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 2;
  RCC_OscInitStruct.PLL.PLLN = 70;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 8;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_3;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_6) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief Peripherals Common Clock Configuration
  * @retval None
  */
void PeriphCommonClock_Config(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  /** Initializes the peripherals clock
  */
  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_ADC|RCC_PERIPHCLK_SPI2
                              |RCC_PERIPHCLK_SPI1;
  PeriphClkInitStruct.PLL3.PLL3M = 4;
  PeriphClkInitStruct.PLL3.PLL3N = 122;
  PeriphClkInitStruct.PLL3.PLL3P = 5;
  PeriphClkInitStruct.PLL3.PLL3Q = 5;
  PeriphClkInitStruct.PLL3.PLL3R = 10;
  PeriphClkInitStruct.PLL3.PLL3RGE = RCC_PLL3VCIRANGE_2;
  PeriphClkInitStruct.PLL3.PLL3VCOSEL = RCC_PLL3VCOWIDE;
  PeriphClkInitStruct.PLL3.PLL3FRACN = 7209;
  PeriphClkInitStruct.Spi123ClockSelection = RCC_SPI123CLKSOURCE_PLL3;
  PeriphClkInitStruct.AdcClockSelection = RCC_ADCCLKSOURCE_PLL3;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_MultiModeTypeDef multimode = {0};
  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV16;
  hadc1.Init.Resolution = ADC_RESOLUTION_16B;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc1.Init.LowPowerAutoWait = DISABLE;
  hadc1.Init.ContinuousConvMode = ENABLE;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ConversionDataManagement = ADC_CONVERSIONDATA_DMA_CIRCULAR;
  hadc1.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  hadc1.Init.LeftBitShift = ADC_LEFTBITSHIFT_NONE;
  hadc1.Init.OversamplingMode = DISABLE;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure the ADC multi-mode
  */
  multimode.Mode = ADC_MODE_INDEPENDENT;
  if (HAL_ADCEx_MultiModeConfigChannel(&hadc1, &multimode) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_5;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_387CYCLES_5;
  sConfig.SingleDiff = ADC_SINGLE_ENDED;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;
  sConfig.OffsetSignedSaturation = DISABLE;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.Timing = 0x10B17DB5;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief I2S2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2S2_Init(void)
{

  /* USER CODE BEGIN I2S2_Init 0 */

  /* USER CODE END I2S2_Init 0 */

  /* USER CODE BEGIN I2S2_Init 1 */

  /* USER CODE END I2S2_Init 1 */
  hi2s2.Instance = SPI2;
  hi2s2.Init.Mode = I2S_MODE_MASTER_FULLDUPLEX;
  hi2s2.Init.Standard = I2S_STANDARD_PHILIPS;
  hi2s2.Init.DataFormat = I2S_DATAFORMAT_16B;
  hi2s2.Init.MCLKOutput = I2S_MCLKOUTPUT_ENABLE;
  hi2s2.Init.AudioFreq = I2S_AUDIOFREQ_48K;
  hi2s2.Init.CPOL = I2S_CPOL_LOW;
  hi2s2.Init.FirstBit = I2S_FIRSTBIT_MSB;
  hi2s2.Init.WSInversion = I2S_WS_INVERSION_DISABLE;
  hi2s2.Init.Data24BitAlignment = I2S_DATA_24BIT_ALIGNMENT_RIGHT;
  hi2s2.Init.MasterKeepIOState = I2S_MASTER_KEEP_IO_STATE_DISABLE;
  if (HAL_I2S_Init(&hi2s2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2S2_Init 2 */

  /* USER CODE END I2S2_Init 2 */

}

/**
  * @brief LPUART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_LPUART1_UART_Init(void)
{

  /* USER CODE BEGIN LPUART1_Init 0 */

  /* USER CODE END LPUART1_Init 0 */

  /* USER CODE BEGIN LPUART1_Init 1 */

  /* USER CODE END LPUART1_Init 1 */
  hlpuart1.Instance = LPUART1;
  hlpuart1.Init.BaudRate = 209700;
  hlpuart1.Init.WordLength = UART_WORDLENGTH_8B;
  hlpuart1.Init.StopBits = UART_STOPBITS_1;
  hlpuart1.Init.Parity = UART_PARITY_NONE;
  hlpuart1.Init.Mode = UART_MODE_TX_RX;
  hlpuart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  hlpuart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  hlpuart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  hlpuart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  hlpuart1.FifoMode = UART_FIFOMODE_DISABLE;
  if (HAL_UART_Init(&hlpuart1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&hlpuart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&hlpuart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&hlpuart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN LPUART1_Init 2 */

  /* USER CODE END LPUART1_Init 2 */

}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_8;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 0x0;
  hspi1.Init.NSSPMode = SPI_NSS_PULSE_ENABLE;
  hspi1.Init.NSSPolarity = SPI_NSS_POLARITY_LOW;
  hspi1.Init.FifoThreshold = SPI_FIFO_THRESHOLD_01DATA;
  hspi1.Init.TxCRCInitializationPattern = SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
  hspi1.Init.RxCRCInitializationPattern = SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
  hspi1.Init.MasterSSIdleness = SPI_MASTER_SS_IDLENESS_00CYCLE;
  hspi1.Init.MasterInterDataIdleness = SPI_MASTER_INTERDATA_IDLENESS_00CYCLE;
  hspi1.Init.MasterReceiverAutoSusp = SPI_MASTER_RX_AUTOSUSP_DISABLE;
  hspi1.Init.MasterKeepIOState = SPI_MASTER_KEEP_IO_STATE_DISABLE;
  hspi1.Init.IOSwap = SPI_IO_SWAP_DISABLE;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_Encoder_InitTypeDef sConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 0;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 4294967295;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  sConfig.EncoderMode = TIM_ENCODERMODE_TI12;
  sConfig.IC1Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC1Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC1Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC1Filter = 4;
  sConfig.IC2Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC2Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC2Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC2Filter = 4;
  if (HAL_TIM_Encoder_Init(&htim2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief USB_OTG_HS Initialization Function
  * @param None
  * @retval None
  */
static void MX_USB_OTG_HS_HCD_Init(void)
{

  /* USER CODE BEGIN USB_OTG_HS_HCD_Init 0 */

  /* USER CODE END USB_OTG_HS_HCD_Init 0 */

  /* USER CODE BEGIN USB_OTG_HS_HCD_Init 1 */

  /* USER CODE END USB_OTG_HS_HCD_Init 1 */
  hhcd_USB_OTG_HS.Instance = USB_OTG_HS;
  hhcd_USB_OTG_HS.Init.Host_channels = 16;
  hhcd_USB_OTG_HS.Init.speed = HCD_SPEED_FULL;
  hhcd_USB_OTG_HS.Init.dma_enable = DISABLE;
  hhcd_USB_OTG_HS.Init.phy_itface = USB_OTG_EMBEDDED_PHY;
  hhcd_USB_OTG_HS.Init.Sof_enable = DISABLE;
  hhcd_USB_OTG_HS.Init.low_power_enable = DISABLE;
  hhcd_USB_OTG_HS.Init.use_external_vbus = DISABLE;
  if (HAL_HCD_Init(&hhcd_USB_OTG_HS) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USB_OTG_HS_HCD_Init 2 */

  /* USER CODE END USB_OTG_HS_HCD_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Stream0_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream0_IRQn);
  /* DMA1_Stream1_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream1_IRQn);
  /* DMA1_Stream2_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream2_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream2_IRQn);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|TFT_DC_Pin
                          |TFT_RST_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(CODEC_NRST_GPIO_Port, CODEC_NRST_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : PC0 PC1 PC2 TFT_DC_Pin
                           CODEC_NRST_Pin TFT_RST_Pin */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|TFT_DC_Pin
                          |CODEC_NRST_Pin|TFT_RST_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : ENC_SW_Pin QA_1_U_Pin */
  GPIO_InitStruct.Pin = ENC_SW_Pin|QA_1_U_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : TFT_CS_Pin */
  GPIO_InitStruct.Pin = TFT_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(TFT_CS_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : QA_3_D_Pin QA_1_D_Pin QA_2_U_Pin QA_2_D_Pin
                           QA_3_U_Pin */
  GPIO_InitStruct.Pin = QA_3_D_Pin|QA_1_D_Pin|QA_2_U_Pin|QA_2_D_Pin
                          |QA_3_U_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*AnalogSwitch Config */
  HAL_SYSCFG_AnalogSwitchConfig(SYSCFG_SWITCH_PC2, SYSCFG_SWITCH_PC2_CLOSE);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(ENC_SW_EXTI_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(ENC_SW_EXTI_IRQn);

  HAL_NVIC_SetPriority(QA_1_U_EXTI_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(QA_1_U_EXTI_IRQn);

  HAL_NVIC_SetPriority(QA_1_D_EXTI_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(QA_1_D_EXTI_IRQn);

  HAL_NVIC_SetPriority(QA_2_U_EXTI_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(QA_2_U_EXTI_IRQn);

  HAL_NVIC_SetPriority(QA_3_D_EXTI_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(QA_3_D_EXTI_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

 /* MPU Configuration */

void MPU_Config(void)
{
  MPU_Region_InitTypeDef MPU_InitStruct = {0};

  /* Disables the MPU */
  HAL_MPU_Disable();

  /** Initializes and configures the Region and the memory to be protected
  */
  MPU_InitStruct.Enable = MPU_REGION_ENABLE;
  MPU_InitStruct.Number = MPU_REGION_NUMBER0;
  MPU_InitStruct.BaseAddress = 0x0;
  MPU_InitStruct.Size = MPU_REGION_SIZE_4GB;
  MPU_InitStruct.SubRegionDisable = 0x87;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
  MPU_InitStruct.AccessPermission = MPU_REGION_NO_ACCESS;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
  MPU_InitStruct.IsShareable = MPU_ACCESS_SHAREABLE;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);
  /* Enables the MPU */
  HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);

}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
