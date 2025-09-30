/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#define TINHIEUNHIETDO_Pin GPIO_PIN_1
#define TINHIEUNHIETDO_GPIO_Port GPIOA
#define TINHIEUKHOI_Pin GPIO_PIN_2
#define TINHIEUKHOI_GPIO_Port GPIOA
#define TINHIEUNHAN_Pin GPIO_PIN_3
#define TINHIEUNHAN_GPIO_Port GPIOA
#define CS_Pin GPIO_PIN_4
#define CS_GPIO_Port GPIOA
#define RES_Pin GPIO_PIN_0
#define RES_GPIO_Port GPIOB
#define DC_Pin GPIO_PIN_1
#define DC_GPIO_Port GPIOB
#define CS1_Pin GPIO_PIN_12
#define CS1_GPIO_Port GPIOB
#define CLK1_Pin GPIO_PIN_13
#define CLK1_GPIO_Port GPIOB
#define MISO1_Pin GPIO_PIN_14
#define MISO1_GPIO_Port GPIOB
#define MOSI1_Pin GPIO_PIN_15
#define MOSI1_GPIO_Port GPIOB
#define T_IRQ_Pin GPIO_PIN_8
#define T_IRQ_GPIO_Port GPIOA
#define TINHIEULUA_Pin GPIO_PIN_9
#define TINHIEULUA_GPIO_Port GPIOA
#define TINHIEUKHIGAS_Pin GPIO_PIN_10
#define TINHIEUKHIGAS_GPIO_Port GPIOA
#define TINHIEUNHIETDO2_Pin GPIO_PIN_11
#define TINHIEUNHIETDO2_GPIO_Port GPIOA
#define TINHIEUKHOI2_Pin GPIO_PIN_12
#define TINHIEUKHOI2_GPIO_Port GPIOA
#define TOUCH_IRQ_Pin GPIO_PIN_4
#define TOUCH_IRQ_GPIO_Port GPIOB
#define TINHIEUKHIGAS2_Pin GPIO_PIN_5
#define TINHIEUKHIGAS2_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
