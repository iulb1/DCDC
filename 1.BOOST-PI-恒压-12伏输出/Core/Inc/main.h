/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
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
#include "stm32g4xx_hal.h"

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
#define ADC_CMP_CURRENT_D_RIGHT_Pin GPIO_PIN_1
#define ADC_CMP_CURRENT_D_RIGHT_GPIO_Port GPIOC
#define CURRENT_OVER_D_RIGHT_Pin GPIO_PIN_2
#define CURRENT_OVER_D_RIGHT_GPIO_Port GPIOC
#define CURRENT_OVER_U_RIGHT_Pin GPIO_PIN_0
#define CURRENT_OVER_U_RIGHT_GPIO_Port GPIOA
#define CMP_CURRENT_U_RIGHT_Pin GPIO_PIN_1
#define CMP_CURRENT_U_RIGHT_GPIO_Port GPIOA
#define ADC_POTETOMETER_CURRENT_Pin GPIO_PIN_2
#define ADC_POTETOMETER_CURRENT_GPIO_Port GPIOA
#define CMP_CURRENT_U_LEFT_Pin GPIO_PIN_3
#define CMP_CURRENT_U_LEFT_GPIO_Port GPIOA
#define CURRENT_OVER_U_LEFT_Pin GPIO_PIN_7
#define CURRENT_OVER_U_LEFT_GPIO_Port GPIOA
#define ADC_CMP_CURRENT_D_LEFT_Pin GPIO_PIN_0
#define ADC_CMP_CURRENT_D_LEFT_GPIO_Port GPIOB
#define CURRENT_OVER_D_LEFT_Pin GPIO_PIN_1
#define CURRENT_OVER_D_LEFT_GPIO_Port GPIOB
#define DEBUG_RX_Pin GPIO_PIN_10
#define DEBUG_RX_GPIO_Port GPIOB
#define DEBUG_TX_Pin GPIO_PIN_11
#define DEBUG_TX_GPIO_Port GPIOB
#define ADC_VOLTAGE_RIGHT_Pin GPIO_PIN_12
#define ADC_VOLTAGE_RIGHT_GPIO_Port GPIOB
#define ADC_TEMP_Pin GPIO_PIN_13
#define ADC_TEMP_GPIO_Port GPIOB
#define ADC_VOLTAGE_LEFT_Pin GPIO_PIN_14
#define ADC_VOLTAGE_LEFT_GPIO_Port GPIOB
#define ADC_POTETOMETER_VOLTAGE_Pin GPIO_PIN_15
#define ADC_POTETOMETER_VOLTAGE_GPIO_Port GPIOB
#define LED2_Pin GPIO_PIN_6
#define LED2_GPIO_Port GPIOC
#define LED1_Pin GPIO_PIN_7
#define LED1_GPIO_Port GPIOC
#define LED3_Pin GPIO_PIN_8
#define LED3_GPIO_Port GPIOC
#define MOS_CTRL_RIGHT_U_Pin GPIO_PIN_8
#define MOS_CTRL_RIGHT_U_GPIO_Port GPIOA
#define MOS_CTRL_RIGHT_D_Pin GPIO_PIN_9
#define MOS_CTRL_RIGHT_D_GPIO_Port GPIOA
#define MOS_CTRL_LEFT_U_Pin GPIO_PIN_10
#define MOS_CTRL_LEFT_U_GPIO_Port GPIOA
#define MOS_CTRL_LEFT_D_Pin GPIO_PIN_11
#define MOS_CTRL_LEFT_D_GPIO_Port GPIOA
#define RS485_RX_EN_Pin GPIO_PIN_5
#define RS485_RX_EN_GPIO_Port GPIOB
#define RS485_TX_Pin GPIO_PIN_6
#define RS485_TX_GPIO_Port GPIOB
#define RS485_RX_Pin GPIO_PIN_7
#define RS485_RX_GPIO_Port GPIOB
#define OLED_SDA_Pin GPIO_PIN_9
#define OLED_SDA_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
