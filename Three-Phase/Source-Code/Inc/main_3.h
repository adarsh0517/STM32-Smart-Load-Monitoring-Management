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
#define Voltage1_Pin GPIO_PIN_0
#define Voltage1_GPIO_Port GPIOA
#define Current1_Pin GPIO_PIN_1
#define Current1_GPIO_Port GPIOA
#define Voltage2_Pin GPIO_PIN_2
#define Voltage2_GPIO_Port GPIOA
#define Current2_Pin GPIO_PIN_3
#define Current2_GPIO_Port GPIOA
#define Voltage3_Pin GPIO_PIN_4
#define Voltage3_GPIO_Port GPIOA
#define Current3_Pin GPIO_PIN_5
#define Current3_GPIO_Port GPIOA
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
#define Backlight_Pin GPIO_PIN_12
#define Backlight_GPIO_Port GPIOB
#define pinA_Pin GPIO_PIN_13
#define pinA_GPIO_Port GPIOB
#define pinB_Pin GPIO_PIN_14
#define pinB_GPIO_Port GPIOB
#define pinC_Pin GPIO_PIN_15
#define pinC_GPIO_Port GPIOB
#define Reset_Pin GPIO_PIN_8
#define Reset_GPIO_Port GPIOA
#define Ok_Select_Pin GPIO_PIN_9
#define Ok_Select_GPIO_Port GPIOA
#define Increase_Pin GPIO_PIN_10
#define Increase_GPIO_Port GPIOA
#define Decrease_Pin GPIO_PIN_11
#define Decrease_GPIO_Port GPIOA
#define RS_Pin GPIO_PIN_12
#define RS_GPIO_Port GPIOA
#define EN_Pin GPIO_PIN_15
#define EN_GPIO_Port GPIOA

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
