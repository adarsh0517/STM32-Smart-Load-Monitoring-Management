# Single-Phase Source Code

/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "lcd.h"
#include "powermeter.h"   // <-- important
#include <math.h>
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

/* USER CODE BEGIN PV */
char lcdBuf[32];       // Buffer for LCD strings
extern char dbg[32];
uint32_t avgRawV = 0;  // raw ADC voltage value
uint32_t avgRawI = 0;  // raw ADC current value
uint32_t lastLCDUpdate = 0;       // Track last time LCD updated
uint32_t lcdRefreshInterval = 500; // Refresh interval in milliseconds
float lastVoltage = 0, lastCurrent = 0, lastPower = 0, lastEnergy = 0, lastPF = 0; // To prevent flicker

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ADC1_Init();
  /* USER CODE BEGIN 2 */
  	  PowerMeter_Init();
	  LCD_Init();
	  LCD_SetCursor(0,2);
	  LCD_SendString("Welcome To");
	  LCD_SetCursor(1,2);
	  LCD_SendString("Power Meter");

	  HAL_Delay(1000);
	  LCD_Clear();


  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  //PowerMeter_DebugRawClean();
	  //	PowerMeter_DebugRaw();
	  //PowerMeter_DebugCurrent();
	 // PowerMeter_Calibrate();
	 // ===== Power Measurement Task =====
	    PowerMeter_Task();

	      // ===== Button Handling =====
	    //  Buttons_Task();

	      // ===== Relay & Buzzer Control =====
	      RelayBuzzer_Task();

	      // ===== LCD Update (non-blocking, prevent flicker) =====
	            if (HAL_GetTick() - lastLCDUpdate >= lcdRefreshInterval)
	            {
	                lastLCDUpdate = HAL_GetTick();

	                // Only update if values changed enough
	                if(fabs(lastVoltage - Voltage_RMS) > 0.1f ||
	                   fabs(lastCurrent - Current_RMS) > 0.01f ||
	                   fabs(lastPower - Power_Watt) > 1.0f)
	                {
	                    lastVoltage = Voltage_RMS;
	                    lastCurrent = Current_RMS;
	                    lastPower   = Power_Watt;


	                   // Line 1: Power Limit & Voltage
	                     LCD_SetCursor(0,0);
						 snprintf(lcdBuf, sizeof(lcdBuf), "L:%3dW  V:%5.1f", Power_Limit, Voltage_RMS);
						 LCD_SendString(lcdBuf);

						 // Line 2: Actual Power & Current
						 LCD_SetCursor(1,0);
						 snprintf(lcdBuf, sizeof(lcdBuf), "P:%3.0fW  I:%4.2f", Power_Watt, Current_RMS);
						 LCD_SendString(lcdBuf);
	                }
	            }

	            // ===== Optional: Small delay for CPU relief =====
	            HAL_Delay(10); // 10ms is enough; keeps loop responsive
	        }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV2;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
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

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ScanConvMode = ADC_SCAN_ENABLE;
  hadc1.Init.ContinuousConvMode = ENABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 2;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_0;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_1;
  sConfig.Rank = ADC_REGULAR_RANK_2;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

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
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, RS_Pin|EN_Pin|D4_Pin|D5_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, D6_Pin|D7_Pin|Relay_module_Pin|Buzzer_Pin
                          |LCD_backlight_Pin|LED_Indication_optional1_Pin|LED_Indication_optional2_Pin|Warning_LED_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : RS_Pin EN_Pin D4_Pin D5_Pin */
  GPIO_InitStruct.Pin = RS_Pin|EN_Pin|D4_Pin|D5_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : D6_Pin D7_Pin Relay_module_Pin Buzzer_Pin
                           LCD_backlight_Pin LED_Indication_optional1_Pin LED_Indication_optional2_Pin Warning_LED_Pin */
  GPIO_InitStruct.Pin = D6_Pin|D7_Pin|Relay_module_Pin|Buzzer_Pin
                          |LCD_backlight_Pin|LED_Indication_optional1_Pin|LED_Indication_optional2_Pin|Warning_LED_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : Reset_Pin Select_ok_Pin Increase_btn_Pin Decrease_btn_Pin */
  GPIO_InitStruct.Pin = Reset_Pin|Select_ok_Pin|Increase_btn_Pin|Decrease_btn_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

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

Main code
#include "powermeter.h"
#include "lcd.h"
#include <math.h>
#include <stdio.h>
#include "main.h"  // for GPIO pins

// ==== Config / Calibration ====
float Voltage_RMS = 0.0f;
float Current_RMS = 0.0f;
float Power_Watt  = 0.0f;
uint16_t rawi = 0;
uint16_t rawv = 0;
uint16_t Power_Limit = 10000;  // default W

#define ADC_BUFFER_SIZE 500
#define SAMPLES 512   // number of samples per cycle calculation
#define VREF 3.3f
#define IREF 1.65f       // full-scale voltage corresponding to maximum current (depends on CT + burden)
#define ADC_RES 4096.0f
char dbg[32];  // buffer for debug LCD prints

// Calibration factors
#define VOLT_CAL 250.0f
#define CURR_CAL 60.0f   // SCT013-060: 1V = 60A

// ==== Globals ====
extern ADC_HandleTypeDef hadc1;
uint16_t adcBuffer[ADC_BUFFER_SIZE];

float OFFSET_V = 0.0f;  // voltage midpoint
float OFFSET_I = 0.0f;  // current midpoint
float NOISE_I = 0.0f;      // auto-calibrated noise floor

float ApparentPower_VA = 0.0f;
float PowerFactor = 0.0f;
float Energy_Wh = 0.0f;

// ==========================
// Initialization
// ==========================
void PowerMeter_Init(void)
{
    uint32_t sumV = 0, sumI = 0;
    ADC_ChannelConfTypeDef sConfig = {0};

    for(int i = 0; i < 200; i++)
    {
        // --- Voltage channel ---
        sConfig.Channel = ADC_CHANNEL_0; // ZMPT
        sConfig.Rank = ADC_REGULAR_RANK_1;
        sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
        HAL_ADC_ConfigChannel(&hadc1, &sConfig);
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
        sumV += HAL_ADC_GetValue(&hadc1);

        // --- Current channel ---
        sConfig.Channel = ADC_CHANNEL_1; // SCT013
        //sConfig.Rank = ADC_REGULAR_RANK_2;
        //sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
        HAL_ADC_ConfigChannel(&hadc1, &sConfig);
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
        sumI += HAL_ADC_GetValue(&hadc1);
    }

    OFFSET_V = sumV / 200.0f; // Voltage midpoint
    OFFSET_I = sumI / 200.0f; // Current midpoint

    float noiseSum = 0;
    sConfig.Channel = ADC_CHANNEL_1;
    HAL_ADC_ConfigChannel(&hadc1, &sConfig);
    for(int i = 0; i < 400; i++)
    {
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
        int rawI = HAL_ADC_GetValue(&hadc1);
        float c = ((int)rawI - (int)OFFSET_I) * (VREF / ADC_RES);
        noiseSum += c*c;
        HAL_ADC_Stop(&hadc1);
    }
    NOISE_I = sqrt(noiseSum / 400.0f) * CURR_CAL;
}

// ==========================
// Power Measurement Task
// ==========================
void PowerMeter_Task(void)
{
    static uint32_t lastCalc = 0;
    if(HAL_GetTick() - lastCalc < 500) return; // 500ms update
    lastCalc = HAL_GetTick();

    double sumV = 0, sumI = 0, sumP = 0;

    ADC_ChannelConfTypeDef sConfig = {0};
    //HAL_ADC_Start(&hadc1);
    for(int i = 0; i < ADC_BUFFER_SIZE; i++)
    {
    	//HAL_ADC_Start(&hadc1);
        // --- Voltage ---
        sConfig.Channel = ADC_CHANNEL_0;
        sConfig.Rank = ADC_REGULAR_RANK_1;
        sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
        HAL_ADC_ConfigChannel(&hadc1, &sConfig);
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
        uint16_t rawV = HAL_ADC_GetValue(&hadc1);

        // --- Current ---
        sConfig.Channel = ADC_CHANNEL_1;
       // sConfig.Rank = ADC_REGULAR_RANK_2;
       // sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
        HAL_ADC_ConfigChannel(&hadc1, &sConfig);
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
        uint16_t rawI = HAL_ADC_GetValue(&hadc1);

        // Convert to volt around 0
        float v = ((int)rawV - (int)OFFSET_V) * (VREF / ADC_RES);
        float c = ((int)rawI - (int)OFFSET_I) * (VREF / ADC_RES);

        sumV += v*v;
        sumI += c*c;
        sumP += v*c;
    }

    float vRMS = sqrt(sumV / ADC_BUFFER_SIZE) * VOLT_CAL;
    float iRMS = sqrt(sumI / ADC_BUFFER_SIZE) * CURR_CAL;

    if(iRMS < NOISE_I*1.5f) iRMS = 0.0f; // apply noise threshold

    //float pWatt = (sumP / ADC_BUFFER_SIZE) * VOLT_CAL * CURR_CAL;
    //if(iRMS == 0.0f || pWatt < 0) pWatt = 0.0f;
    float pWatt = Current_RMS * Voltage_RMS ;
    Voltage_RMS = vRMS;
    Current_RMS = iRMS;
    Power_Watt  = pWatt;

    ApparentPower_VA = Voltage_RMS * Current_RMS;
    PowerFactor = (ApparentPower_VA > 1e-3) ? (Power_Watt / ApparentPower_VA) : 0;

    // Energy integration in Wh
    static uint32_t lastEnergyUpdate = 0;
    if(HAL_GetTick() - lastEnergyUpdate >= 1000)
    {
        lastEnergyUpdate = HAL_GetTick();
        Energy_Wh += (Power_Watt / 3600.0f);
    }
}



// ==========================
// Buttons
// ==========================
void PowerMeter_Calibrate(void)
{
    ADC_ChannelConfTypeDef sConfig = {0};
    const int N = 600; // lots of samples for stable offset
    uint32_t sumV = 0, sumI = 0;
    double noiseSum = 0.0;

    // Read voltage channel N times
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;

    sConfig.Channel = ADC_CHANNEL_0; // PA0 = voltage
    HAL_ADC_ConfigChannel(&hadc1, &sConfig);
    for (int i = 0; i < N; ++i) {
        HAL_ADC_Start(&hadc1);
        if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK) {
            sumV += HAL_ADC_GetValue(&hadc1);
        }
        HAL_ADC_Stop(&hadc1);
        HAL_Delay(1);
    }

    sConfig.Channel = ADC_CHANNEL_1; // PA1 = current
    HAL_ADC_ConfigChannel(&hadc1, &sConfig);
    for (int i = 0; i < N; ++i) {
        HAL_ADC_Start(&hadc1);
        if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK) {
            uint16_t rawI = HAL_ADC_GetValue(&hadc1);
            sumI += rawI;
        }
        HAL_ADC_Stop(&hadc1);
        HAL_Delay(1);
    }

    OFFSET_V = (float)sumV / (float)N;
    OFFSET_I = (float)sumI / (float)N;

    // compute noise floor for current (in amps) using additional samples
    sConfig.Channel = ADC_CHANNEL_1;
    HAL_ADC_ConfigChannel(&hadc1, &sConfig);
    const int M = 400;
    for (int i = 0; i < M; ++i) {
        HAL_ADC_Start(&hadc1);
        if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK) {
            uint16_t rawI = HAL_ADC_GetValue(&hadc1);
            float c = ((int)rawI - (int)OFFSET_I) * (VREF / ADC_RES);
            noiseSum += c * c;
        }
        HAL_ADC_Stop(&hadc1);
        HAL_Delay(1);
    }
    NOISE_I = sqrt(noiseSum / (double)M) * CURR_CAL;

    // Optional tiny display to confirm
    char buf[32];
    LCD_Clear();
    snprintf(buf, sizeof(buf), "OffV:%d", (int)OFFSET_V);
    LCD_SetCursor(0,0); LCD_SendString(buf);
    snprintf(buf, sizeof(buf)," OffI:%d", (int)OFFSET_I);
    LCD_SetCursor(1,0); LCD_SendString(buf);
    HAL_Delay(1000);
    LCD_Clear();
    snprintf(buf, sizeof(buf), "NOISE_I:%.3fA", NOISE_I);
    LCD_SetCursor(0,0); LCD_SendString(buf);
    HAL_Delay(100);
}

void PowerMeter_DebugRawClean(void)
{
    const int N = 400;
    uint32_t minRaw = 0xFFFFFFFF, maxRaw = 0, sumRaw = 0;
    double sumVsq = 0.0;
    uint16_t raw;
    ADC_ChannelConfTypeDef sConfig = {0};

    sConfig.Channel = ADC_CHANNEL_0;
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
    HAL_ADC_ConfigChannel(&hadc1, &sConfig);

    for (int i = 0; i < N; ++i) {
        HAL_ADC_Start(&hadc1);
        if (HAL_ADC_PollForConversion(&hadc1, 10) != HAL_OK) { HAL_ADC_Stop(&hadc1); continue; }
        raw = HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1);

        if (raw < minRaw) minRaw = raw;
        if (raw > maxRaw) maxRaw = raw;
        sumRaw += raw;

        float v_rel = ((int)raw - (int)OFFSET_V) * (VREF / ADC_RES);
        sumVsq += v_rel * v_rel;
    }

    double avgRaw = (double)sumRaw / (double)N;
    double vAvg_adc = (avgRaw / 4095.0) * VREF;   // average ADC pin voltage
    double vRMS_adc = sqrt(sumVsq / (double)N);  // RMS of AC around OFFSET (volts)

    // Print two screens on LCD clearly
    char buf[17];
    LCD_Clear();
    snprintf(buf, sizeof(buf), "min:%4lu", (unsigned long)minRaw);
    LCD_SetCursor(0,0); LCD_SendString(buf);
    snprintf(buf, sizeof(buf), "max:%4lu",(unsigned long)maxRaw);
    LCD_SetCursor(1,0); LCD_SendString(buf);
    HAL_Delay(1000);
    LCD_Clear();
    snprintf(buf, sizeof(buf), "avg:%4lu", (unsigned long)(uint32_t)avgRaw);
    LCD_SetCursor(0,0); LCD_SendString(buf);
    snprintf(buf, sizeof(buf), "Vavg:%.3f",(float)vAvg_adc);
    LCD_SetCursor(1,0); LCD_SendString(buf);
    HAL_Delay(1000);

    LCD_Clear();
    snprintf(buf, sizeof(buf), "Vrms_adc:%5.3fV", (float)vRMS_adc);
    LCD_SetCursor(0,0); LCD_SendString(buf);
    snprintf(buf, sizeof(buf), "OFFSET:%4d", (int)OFFSET_V);
    LCD_SetCursor(1,0); LCD_SendString(buf);
    HAL_Delay(1200);
}
void PowerMeter_DebugCurrent(void)
{
    const int N = 400;
    uint32_t minRaw = 0xFFFFFFFF, maxRaw = 0, sumRaw = 0;
    double sumIsq = 0.0;
    uint16_t raw;
    ADC_ChannelConfTypeDef sConfig = {0};

    // Configure ADC channel for current sensor (PA1)
    sConfig.Channel = ADC_CHANNEL_1;  // change to current channel
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
    HAL_ADC_ConfigChannel(&hadc1, &sConfig);

    for (int i = 0; i < N; ++i) {
        HAL_ADC_Start(&hadc1);
        if (HAL_ADC_PollForConversion(&hadc1, 10) != HAL_OK) { HAL_ADC_Stop(&hadc1); continue; }
        raw = HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1);

        if (raw < minRaw) minRaw = raw;
        if (raw > maxRaw) maxRaw = raw;
        sumRaw += raw;

        // Convert ADC counts to current (Amps) relative to OFFSET_I
        float i_rel = ((int)raw - (int)OFFSET_I) * (IREF / ADC_RES);
        sumIsq += i_rel * i_rel;
    }

    double avgRaw = (double)sumRaw / (double)N;
    double iAvg_adc = (avgRaw / 4095.0) * IREF;   // average ADC pin voltage -> current
    double iRMS_adc = sqrt(sumIsq / (double)N);   // RMS current around OFFSET_I

    // Display min/max/avg on LCD
    char buf[17];
    LCD_Clear();
    snprintf(buf, sizeof(buf), "Imin:%4lu", (unsigned long)minRaw);
    LCD_SetCursor(0,0); LCD_SendString(buf);
    snprintf(buf, sizeof(buf), "Imax:%4lu",(unsigned long)maxRaw);
    LCD_SetCursor(1,0); LCD_SendString(buf);
    HAL_Delay(1000);

    LCD_Clear();
    snprintf(buf, sizeof(buf), "Iavg:%4lu", (unsigned long)(uint32_t)avgRaw);
    LCD_SetCursor(0,0); LCD_SendString(buf);
    snprintf(buf, sizeof(buf), "IavgA:%.3f",(float)iAvg_adc);
    LCD_SetCursor(1,0); LCD_SendString(buf);
    HAL_Delay(1000);

    LCD_Clear();
    snprintf(buf, sizeof(buf), "Irms:%.3fA", (float)iRMS_adc);
    LCD_SetCursor(0,0); LCD_SendString(buf);
    snprintf(buf, sizeof(buf), "OFFSET:%4d", (int)OFFSET_I);
    LCD_SetCursor(1,0); LCD_SendString(buf);
    HAL_Delay(1200);
}

void PowerMeter_DebugRaw(void)
{

    // --- Read Voltage Channel (ADC0) ---
    ADC_ChannelConfTypeDef sConfig = {0};
    sConfig.Channel = ADC_CHANNEL_0;
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
    HAL_ADC_ConfigChannel(&hadc1, &sConfig);

    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
    rawv = HAL_ADC_GetValue(&hadc1);

    // --- Read Current Channel (ADC1) ---
    sConfig.Channel = ADC_CHANNEL_1;
    HAL_ADC_ConfigChannel(&hadc1, &sConfig);

    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
    rawi = HAL_ADC_GetValue(&hadc1);

    // --- Display on LCD ---
    LCD_Clear();
    LCD_SetCursor(0,0);
    sprintf(dbg, "Vraw:%4u", rawv);
    LCD_SendString(dbg);

    LCD_SetCursor(1,0);
    sprintf(dbg, "Iraw:%4u", rawi);
    LCD_SendString(dbg);

    HAL_Delay(1000);
}

void Buttons_Task(void)
{
    static uint32_t lastBtnCheck = 0;
    if(HAL_GetTick() - lastBtnCheck < 100) return;
    lastBtnCheck = HAL_GetTick();

    uint8_t reset = (HAL_GPIO_ReadPin(GPIOA, Reset_Pin) == GPIO_PIN_RESET);
    uint8_t ok    = (HAL_GPIO_ReadPin(GPIOA, Select_ok_Pin) == GPIO_PIN_RESET);
    uint8_t inc   = (HAL_GPIO_ReadPin(GPIOA, Increase_btn_Pin) == GPIO_PIN_RESET);
    uint8_t dec   = (HAL_GPIO_ReadPin(GPIOA, Decrease_btn_Pin) == GPIO_PIN_RESET);

    if(reset)
    {
        Power_Limit = 5000;
        LCD_Clear();
        LCD_SetCursor(0,0);
        LCD_SendString("Reset Limit");
        HAL_Delay(500);
    }

    if(inc) Power_Limit += 500;
    if(dec && Power_Limit > 500) Power_Limit -= 500;

    if(ok)
    {
        LCD_Clear();
        LCD_SetCursor(0,0);
        LCD_SendString("Limit Saved");
        HAL_Delay(500);
    }
}

// ==========================
// Relay & Buzzer
// ==========================
void RelayBuzzer_Task(void)
{
    if(Power_Watt > Power_Limit)
    {
        HAL_GPIO_WritePin(Relay_module_GPIO_Port, Relay_module_Pin, GPIO_PIN_RESET);
        HAL_GPIO_TogglePin(Buzzer_GPIO_Port, Buzzer_Pin);
    }
    else
    {
        HAL_GPIO_WritePin(Relay_module_GPIO_Port, Relay_module_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_RESET);
    }
}

/*
void PowerMeter_Task_working(void)
{
    double sumV = 0, sumI = 0, sumP = 0;

    for (int n = 0; n < SAMPLES; n++)
    {
        // --- Read Voltage ---
        ADC_ChannelConfTypeDef sConfig = {0};
        sConfig.Channel = ADC_CHANNEL_0;
        sConfig.Rank = ADC_REGULAR_RANK_1;
        sConfig.SamplingTime = ADC_SAMPLETIME_55CYCLES_5; // faster sampling
        HAL_ADC_ConfigChannel(&hadc1, &sConfig);
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
        uint16_t rawV = HAL_ADC_GetValue(&hadc1);

        // --- Read Current ---
        sConfig.Channel = ADC_CHANNEL_1;
        HAL_ADC_ConfigChannel(&hadc1, &sConfig);
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
        uint16_t rawI = HAL_ADC_GetValue(&hadc1);

        // Convert to real values
        float v = ((int)rawV - (int)OFFSET_V) * (VREF / ADC_RES);
        float i = ((int)rawI - (int)OFFSET_I) * (VREF / ADC_RES);

        sumV += v * v;
        sumI += i * i;
        sumP += v * i;
    }

    // === RMS ===
    Voltage_RMS = sqrt(sumV / SAMPLES) * VOLT_CAL;
    Current_RMS = sqrt(sumI / SAMPLES) * CURR_CAL;

    // === Power ===
    Power_Watt = (sumP / SAMPLES) * VOLT_CAL * CURR_CAL;
    if (Power_Watt < 0) Power_Watt = 0; // prevent negative

    // === Apparent Power & PF ===
    ApparentPower_VA = Voltage_RMS * Current_RMS;
    PowerFactor = (ApparentPower_VA > 0.001f) ? (Power_Watt / ApparentPower_VA) : 0;

   // === Display ===
    LCD_Clear();
    LCD_SetCursor(0,0);
    LCD_Printf("V:%3.0f I:%1.2f", Voltage_RMS, Current_RMS);
    LCD_SetCursor(1,0);
    LCD_Printf("P:%4.0f PF:%1.2f", Power_Watt, PowerFactor);
}
// ==========================
// Power Measurement Task
// ==========================
void PowerMeter_Task1(void)
{
    static uint32_t lastCalc = 0;
    if(HAL_GetTick() - lastCalc < 500) return; // every 500ms
    lastCalc = HAL_GetTick();

    double sumV = 0, sumI = 0, sumP = 0;
    double avgRawV = 0, avgRawI = 0;

    ADC_ChannelConfTypeDef sConfig = {0};

    for(int i = 0; i < ADC_BUFFER_SIZE; i += 2)
    {
        // ---- Read voltage channel ----
        sConfig.Channel = ADC_CHANNEL_0;
        sConfig.Rank = ADC_REGULAR_RANK_1;
        sConfig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
        HAL_ADC_ConfigChannel(&hadc1, &sConfig);
        //HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
        uint16_t rawV = HAL_ADC_GetValue(&hadc1);

        // ---- Read current channel ----
        sConfig.Channel = ADC_CHANNEL_1;
        HAL_ADC_ConfigChannel(&hadc1, &sConfig);
        //HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
        uint16_t rawI = HAL_ADC_GetValue(&hadc1);

        avgRawV += rawV;
        avgRawI += rawI;

        float v = ((int)rawV - (int)OFFSET_V) * (VREF / ADC_RES);
        float c = ((int)rawI - (int)OFFSET_I) * (VREF / ADC_RES);

        sumV += v*v;
        sumI += c*c;
        sumP += v*c;
    }

    avgRawV /= (ADC_BUFFER_SIZE/2);
    avgRawI /= (ADC_BUFFER_SIZE/2);

    // Sensor error check
    if(fabs(avgRawV - OFFSET_V) > 500 || fabs(avgRawI - OFFSET_I) > 500)
    {
        static uint8_t shownError = 0;
        if(!shownError)
        {
            shownError = 1;
            LCD_Clear();
            LCD_SetCursor(0,0);
            LCD_SendString("SENSOR ERROR");
            LCD_SetCursor(1,0);
            LCD_SendString("Check wiring!");

            // === Sensor Fault Alert ===
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_SET); // LED ON
            HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_SET);
        }

        Voltage_RMS = 0;
        Current_RMS = 0;
        Power_Watt = 0;
        ApparentPower_VA = 0;
        PowerFactor = 0;
        return;
    }
    else
    {
        static uint8_t shownError = 1;
        if(shownError)
        {
            shownError = 0;
            LCD_Clear();
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_RESET); // LED OFF
            HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_RESET);
        }
    }

    // RMS calculations
    float vRMS = sqrt(sumV / (ADC_BUFFER_SIZE/2)) * VOLT_CAL;
    float iRMS = sqrt(sumI / (ADC_BUFFER_SIZE/2)) * CURR_CAL;

    // Apply auto-calibrated noise threshold
    if(iRMS < NOISE_I * 1.5f) iRMS = 0.0f;

    float pWatt = (sumP / (ADC_BUFFER_SIZE/2)) * VOLT_CAL * CURR_CAL;
    if (iRMS == 0.0f || pWatt < 0) pWatt = 0.0f;

    Voltage_RMS = vRMS;
    Current_RMS = iRMS;
    Power_Watt  = pWatt;

    ApparentPower_VA = Voltage_RMS * Current_RMS;
    PowerFactor = (ApparentPower_VA > 1e-3) ? (Power_Watt / ApparentPower_VA) : 0;

    // Energy integration (Wh)
    static uint32_t lastEnergyUpdate = 0;
    if(HAL_GetTick() - lastEnergyUpdate >= 1000)
    {
        lastEnergyUpdate = HAL_GetTick();
        Energy_Wh += (Power_Watt / 3600.0f);
    }
}*/
