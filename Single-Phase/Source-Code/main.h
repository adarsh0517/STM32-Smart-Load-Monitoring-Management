/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define Voltage_Pin GPIO_PIN_0
#define Voltage_GPIO_Port GPIOA
#define CT_Pin GPIO_PIN_1
#define CT_GPIO_Port GPIOA
#define RS_Pin GPIO_PIN_12
#define RS_GPIO_Port GPIOA
#define EN_Pin GPIO_PIN_15
#define EN_GPIO_Port GPIOA
#define D4_Pin GPIO_PIN_6
#define D4_GPIO_Port GPIOA
#define D5_Pin GPIO_PIN_7
#define D5_GPIO_Port GPIOA
#define D6_Pin GPIO_PIN_0
#define D6_GPIO_Port GPIOB
#define D7_Pin GPIO_PIN_1
#define D7_GPIO_Port GPIOB
#define Relay_module_Pin GPIO_PIN_10
#define Relay_module_GPIO_Port GPIOB
#define Buzzer_Pin GPIO_PIN_11
#define Buzzer_GPIO_Port GPIOB
#define LCD_backlight_Pin GPIO_PIN_12
#define LCD_backlight_GPIO_Port GPIOB
#define LED_Indication_optional1_Pin GPIO_PIN_13
#define LED_Indication_optional1_GPIO_Port GPIOB
#define LED_Indication_optional2_Pin GPIO_PIN_14
#define LED_Indication_optional2_GPIO_Port GPIOB
#define Reset_Pin GPIO_PIN_8
#define Reset_GPIO_Port GPIOA
#define Select_ok_Pin GPIO_PIN_9
#define Select_ok_GPIO_Port GPIOA
#define Increase_btn_Pin GPIO_PIN_10
#define Increase_btn_GPIO_Port GPIOA
#define Decrease_btn_Pin GPIO_PIN_11
#define Decrease_btn_GPIO_Port GPIOA
#define Warning_LED_Pin GPIO_PIN_9
#define Warning_LED_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
