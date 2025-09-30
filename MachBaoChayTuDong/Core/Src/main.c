/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
//#include "Flash.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include "ili9341.h"
#include "fonts.h"
#include "Flash.h"
#include "Img.h"

#include "pins_ext.h"
#include "config_pin.h"
#include <math.h>
#include "T_ILI9341.h"
#include "soft_spi1.h"
#include <touch.h>
#include "stdio.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* ---------------------------------------------- FLASH ------------------------------------------------------*/
#define PAGE_SIZE     0x1000
#define ADDR_1       (0x0800FC00)
#define ADDR_2       (ADDR_1 + PAGE_SIZE)
#define ADDR_3       (ADDR_2 + PAGE_SIZE)
#define ADDR_4       (ADDR_3 + PAGE_SIZE)
#define ADDR_5       (ADDR_4 + PAGE_SIZE)
#define ADDR_6       (ADDR_5 + PAGE_SIZE)
#define ADDR_7       (ADDR_6 + PAGE_SIZE)
#define ADDR_8       (ADDR_7 + PAGE_SIZE)
#define ADDR_9       (ADDR_8 + PAGE_SIZE)
#define ADDR_10      (ADDR_9 + PAGE_SIZE)
#define ADDR_11      (ADDR_10 + PAGE_SIZE)
#define ADDR_12      (ADDR_11 + PAGE_SIZE)
#define ADDR_13      (ADDR_12 + PAGE_SIZE)
#define ADDR_14      (ADDR_13 + PAGE_SIZE)
#define ADDR_15      (ADDR_14 + PAGE_SIZE)
#define ADDR_16      (ADDR_15 + PAGE_SIZE)
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
RTC_HandleTypeDef hrtc;

SPI_HandleTypeDef hspi1;

TIM_HandleTypeDef htim1;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
/* ---------------------------------------------- KHAI BAO CAC BIEN ------------------------------------------------------*/
int16_t x;
int16_t y;
int NhietDo_Nguong1 = 50, Khoi_Nguong1 = 50, KhiGas_Nguong1 = 50,
		Lua_Nguong1 = 50;
int NhietDo_Nguong2 = 50, Khoi_Nguong2 = 80, KhiGas_Nguong2 = 80;

uint8_t DaLuuNhietDo,DaLuuKhoi,DaLuuKhiGas,DaLuuLua;
uint32_t DelayMillis;
uint16_t ToaDoX, ToaDoY;

int NhietDo, Khoi, KhiGas, Lua;
char NDArrSETUP[50], KArrSETUP[50], KGArrSETUP[50], LArrSETUP[50];
volatile uint8_t Mode, Save, Exit;
char arrND[50], arrK[50], arrKG[50], arrL[50];
char arrNND[50], arrNK[50], arrNKG[50], arrNL[50];
char rx_buffer[50];
char received_char;
int current_index = 0;
int a, b, GiaTriNhietDoLuu, GiaTriKhoiLuu, GiaTriKhiGasLuu, GiaTriLuaLuu;
RTC_DateTypeDef DateND , DateK , DateKG , DateL;
bool ModeFlag;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM1_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_RTC_Init(void);
/* USER CODE BEGIN PFP */
void Setup_LCD(void);
void HienThiLCD(void);
void Touch_Init(void);
void Check_Cam_Ung(void);
void TrangThaiBinhThuongNhietDo(void);
void TrangThaiBinhThuongKhoi(void);
void TrangThaiBinhThuongKhiGas(void);
void TrangThaiBinhThuongLua(void);
void TrangThaiNhietDo(void);
void TrangThaiNhietDo2(void);
void TrangThaiKhoi(void);
void TrangThaiKhoi2(void);
void TrangThaiKhiGas(void);
void TrangThaiKhiGas2(void);
void TrangThaiLua(void);
void ChuyenDuLieu(char *data);
void NhanDuLieuTuSlave(void);
void HienThiLCD(void);
void ModeHienThi(void);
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
  MX_TIM1_Init();
  MX_SPI1_Init();
  MX_USART1_UART_Init();
  MX_RTC_Init();
  /* USER CODE BEGIN 2 */
  ILI9341_Unselect();
	ILI9341_Init();
	Touch_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	NhietDo_Nguong1 = FlashRead(ADDR_1);
	Khoi_Nguong1 = FlashRead(ADDR_2);
	KhiGas_Nguong1 = FlashRead(ADDR_3);
	Lua_Nguong1 = FlashRead(ADDR_4);
	NhietDo_Nguong2 = FlashRead(ADDR_5);
	Khoi_Nguong2 = FlashRead(ADDR_6);
	KhiGas_Nguong2 = FlashRead(ADDR_7);
	Setup_LCD();
	while (1)
	{
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		NhanDuLieuTuSlave();
		ChuyenDuLieu(rx_buffer);
		Check_Cam_Ung();





/*--------------------------------------------------XU LI DU LIEU------------------------------------------------*/

		if (NhietDo < NhietDo_Nguong1)
		{
			TrangThaiBinhThuongNhietDo();
			DaLuuNhietDo = 0;
		}
		else if (NhietDo >= NhietDo_Nguong1 && NhietDo < NhietDo_Nguong2 && DaLuuNhietDo == 0)
		{
			TrangThaiNhietDo();
		    GiaTriNhietDoLuu = NhietDo;
		    HAL_RTC_GetDate(&hrtc, &DateND, RTC_FORMAT_BIN);
		    FlashErase(ADDR_9);
		    Flash_SaveDate(ADDR_9 , &DateND);
		    FlashErase(ADDR_13);
		    FlashWrite(GiaTriNhietDoLuu , ADDR_13);
			DaLuuNhietDo = 1;
		}
		else if (NhietDo > NhietDo_Nguong2)
		{
			TrangThaiNhietDo2();
			DaLuuNhietDo = 2;
		}



		if (Khoi < Khoi_Nguong1)
		{
			TrangThaiBinhThuongKhoi();
			DaLuuKhoi = 0;
		}
		else if (Khoi >= Khoi_Nguong1 && Khoi < Khoi_Nguong2 && DaLuuKhoi == 0)
		{
			TrangThaiKhoi();
		    GiaTriKhoiLuu = Khoi;
		    HAL_RTC_GetDate(&hrtc, &DateK, RTC_FORMAT_BIN);
		    FlashErase(ADDR_10);
		    Flash_SaveDate(ADDR_10 , &DateK);
		    FlashErase(ADDR_14);
		    FlashWrite(GiaTriKhoiLuu , ADDR_14);
			DaLuuKhoi = 1;
		}
		else if (Khoi > Khoi_Nguong2)
		{
			TrangThaiKhoi2();
			DaLuuKhoi = 2;
		}



		if (KhiGas < KhiGas_Nguong1)
		{
		    TrangThaiBinhThuongKhiGas();
		    DaLuuKhiGas = 0;
		}
		else if (KhiGas >= KhiGas_Nguong1 && KhiGas < KhiGas_Nguong2 && DaLuuKhiGas == 0)
		{
		    TrangThaiKhiGas();
		    GiaTriKhiGasLuu = KhiGas;
		    HAL_RTC_GetDate(&hrtc, &DateKG, RTC_FORMAT_BIN);
		    FlashErase(ADDR_11);
		    Flash_SaveDate(ADDR_11 , &DateKG);
		    FlashErase(ADDR_15);
		    FlashWrite(GiaTriKhiGasLuu , ADDR_15);
		    DaLuuKhiGas = 1;
		}
		else if (KhiGas > KhiGas_Nguong2)
		{
			TrangThaiKhiGas2();
			DaLuuKhiGas = 2;
		}






		if (Lua < Lua_Nguong1)
		{
			TrangThaiBinhThuongLua();
			DaLuuLua = 0;
		}
		else if (Lua >= Lua_Nguong1 && DaLuuLua == 0)
		{
			TrangThaiLua();
			GiaTriLuaLuu = Lua;
		    HAL_RTC_GetDate(&hrtc, &DateL, RTC_FORMAT_BIN);
		    FlashErase(ADDR_12);
		    Flash_SaveDate(ADDR_12 , &DateL);
		    FlashErase(ADDR_16);
		    FlashWrite(GiaTriLuaLuu , ADDR_16);
			DaLuuLua = 1;
		}


		ModeHienThi();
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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_RTC;
  PeriphClkInit.RTCClockSelection = RCC_RTCCLKSOURCE_LSI;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief RTC Initialization Function
  * @param None
  * @retval None
  */
static void MX_RTC_Init(void)
{

  /* USER CODE BEGIN RTC_Init 0 */

  /* USER CODE END RTC_Init 0 */

  RTC_TimeTypeDef sTime = {0};
  RTC_DateTypeDef DateToUpdate = {0};

  /* USER CODE BEGIN RTC_Init 1 */

  /* USER CODE END RTC_Init 1 */

  /** Initialize RTC Only
  */
  hrtc.Instance = RTC;
  hrtc.Init.AsynchPrediv = RTC_AUTO_1_SECOND;
  hrtc.Init.OutPut = RTC_OUTPUTSOURCE_ALARM;
  if (HAL_RTC_Init(&hrtc) != HAL_OK)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN Check_RTC_BKUP */

  /* USER CODE END Check_RTC_BKUP */

  /** Initialize RTC and set the Time and Date
  */
  sTime.Hours = 0x0;
  sTime.Minutes = 0x0;
  sTime.Seconds = 0x0;

  if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BCD) != HAL_OK)
  {
    Error_Handler();
  }
  DateToUpdate.WeekDay = RTC_WEEKDAY_SATURDAY;
  DateToUpdate.Month = RTC_MONTH_DECEMBER;
  DateToUpdate.Date = 0x15;
  DateToUpdate.Year = 0x24;

  if (HAL_RTC_SetDate(&hrtc, &DateToUpdate, RTC_FORMAT_BCD) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN RTC_Init 2 */

  /* USER CODE END RTC_Init 2 */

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
  hspi1.Init.CLKPolarity = SPI_POLARITY_HIGH;
  hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 8000;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 999;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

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
  HAL_GPIO_WritePin(GPIOA, TINHIEUNHIETDO_Pin|TINHIEUKHOI_Pin|CS_Pin|TINHIEULUA_Pin
                          |TINHIEUKHIGAS_Pin|TINHIEUNHIETDO2_Pin|TINHIEUKHOI2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, RES_Pin|DC_Pin|CS1_Pin|CLK1_Pin
                          |MISO1_Pin|MOSI1_Pin|TOUCH_IRQ_Pin|TINHIEUKHIGAS2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : TINHIEUNHIETDO_Pin TINHIEUKHOI_Pin CS_Pin TINHIEULUA_Pin
                           TINHIEUKHIGAS_Pin TINHIEUNHIETDO2_Pin TINHIEUKHOI2_Pin */
  GPIO_InitStruct.Pin = TINHIEUNHIETDO_Pin|TINHIEUKHOI_Pin|CS_Pin|TINHIEULUA_Pin
                          |TINHIEUKHIGAS_Pin|TINHIEUNHIETDO2_Pin|TINHIEUKHOI2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : TINHIEUNHAN_Pin */
  GPIO_InitStruct.Pin = TINHIEUNHAN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(TINHIEUNHAN_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : RES_Pin DC_Pin CS1_Pin CLK1_Pin
                           MISO1_Pin MOSI1_Pin TOUCH_IRQ_Pin TINHIEUKHIGAS2_Pin */
  GPIO_InitStruct.Pin = RES_Pin|DC_Pin|CS1_Pin|CLK1_Pin
                          |MISO1_Pin|MOSI1_Pin|TOUCH_IRQ_Pin|TINHIEUKHIGAS2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : T_IRQ_Pin */
  GPIO_InitStruct.Pin = T_IRQ_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(T_IRQ_GPIO_Port, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */




/* ---------------------------------------------- KHOI TAO MAN HINH ------------------------------------------------------*/





void Setup_LCD(void)
{
	ILI9341_FillScreen(ILI9341_WHITE);
	ILI9341_DrawImage(190, 0, 50, 50, (const uint16_t*) gImage_LOGO);
	ILI9341_WriteString(50, 130, "LUU HOANG PHUC", Font_11x18, ILI9341_BLUE,
	ILI9341_WHITE);
	ILI9341_WriteString(80, 150, "41901017", Font_11x18, ILI9341_BLUE,
	ILI9341_WHITE);
	ILI9341_WriteString(50, 170, "DO AN TONG HOP", Font_11x18, ILI9341_BLUE,
	ILI9341_WHITE);
	HAL_Delay(1000);
	ILI9341_FillScreen(ILI9341_WHITE);
	ILI9341_FillRectangle(30, 180, 70, 50, ILI9341_CYAN);
	ILI9341_FillRectangle(140, 180, 70, 50, ILI9341_CYAN);
	ILI9341_FillRectangle(30, 240, 70, 50, ILI9341_CYAN);
	ILI9341_FillRectangle(140, 240, 70, 50, ILI9341_CYAN);
}

void HienThiLCD(void)
{
	sprintf(NDArrSETUP, "%d     ", NhietDo);
	sprintf(KArrSETUP, "%d     ", Khoi);
	sprintf(KGArrSETUP, "%d     ", KhiGas);
	sprintf(LArrSETUP, "%d     ", Lua);
	ILI9341_WriteString(60, 10, "THONG SO", Font_16x26, ILI9341_RED,
	ILI9341_WHITE);

	ILI9341_WriteString(10, 50, "NHIET DO : ", Font_11x18, ILI9341_BLUE,
	ILI9341_WHITE);
	ILI9341_WriteString(150, 50, NDArrSETUP, Font_11x18, ILI9341_BLUE,
	ILI9341_WHITE);
	ILI9341_WriteString(200, 50, "'C", Font_11x18, ILI9341_BLUE,
	ILI9341_WHITE);

	ILI9341_WriteString(10, 80, "KHOI : ", Font_11x18, ILI9341_GREEN,
	ILI9341_WHITE);
	ILI9341_WriteString(150, 80, KArrSETUP, Font_11x18, ILI9341_GREEN,
	ILI9341_WHITE);
	ILI9341_WriteString(200, 80, "%", Font_11x18, ILI9341_GREEN,
	ILI9341_WHITE);

	ILI9341_WriteString(10, 110, "KHI GAS : ", Font_11x18, ILI9341_MAGENTA,
	ILI9341_WHITE);
	ILI9341_WriteString(150, 110, KGArrSETUP, Font_11x18, ILI9341_MAGENTA,
	ILI9341_WHITE);
	ILI9341_WriteString(200, 110, "%", Font_11x18, ILI9341_MAGENTA,
	ILI9341_WHITE);

	ILI9341_WriteString(10, 140, "LUA : ", Font_11x18, ILI9341_CYAN,
	ILI9341_WHITE);
	ILI9341_WriteString(150, 140, LArrSETUP, Font_11x18, ILI9341_CYAN,
	ILI9341_WHITE);
	ILI9341_WriteString(200, 140, "%", Font_11x18, ILI9341_CYAN,
	ILI9341_WHITE);

	ILI9341_WriteString(50, 195, "Set", Font_11x18, ILI9341_WHITE,
	ILI9341_CYAN);
	ILI9341_WriteString(155, 195, "Save", Font_11x18, ILI9341_WHITE,
	ILI9341_CYAN);
	ILI9341_WriteString(45, 255, "Tang", Font_11x18, ILI9341_WHITE,
	ILI9341_CYAN);
	ILI9341_WriteString(155, 255, "Giam", Font_11x18, ILI9341_WHITE,
	ILI9341_CYAN);
}





/* ---------------------------------------------- CAM UNG ------------------------------------------------------*/




void Touch_Init(void)
{
	soft_spi_set_bit_order1(SPI_MSB_FIRST);
	soft_spi_set_data_mode1(SPI_MODE0);
	soft_spi_set_clock_divider1(SPI_CLOCK_DIV2);
	TouchCalibrate();
}
void Check_Cam_Ung(void)
{
	TouchGetCalibratedPoint(&x, &y);
}





/* ---------------------------------------------- CANH BAO ------------------------------------------------------*/



	/*--------------------------------------------BT-------------------------------------------------------*/

void TrangThaiBinhThuongNhietDo(void)
{
	HAL_GPIO_WritePin(TINHIEUNHIETDO_GPIO_Port, TINHIEUNHIETDO_Pin, 0);
	HAL_GPIO_WritePin(TINHIEUNHIETDO2_GPIO_Port, TINHIEUNHIETDO2_Pin, 0);
}
void TrangThaiBinhThuongKhoi(void)
{
	HAL_GPIO_WritePin(TINHIEUKHOI_GPIO_Port, TINHIEUKHOI_Pin, 0);
	HAL_GPIO_WritePin(TINHIEUKHOI2_GPIO_Port, TINHIEUKHOI2_Pin, 0);
}
void TrangThaiBinhThuongKhiGas(void)
{
	HAL_GPIO_WritePin(TINHIEUKHIGAS_GPIO_Port, TINHIEUKHIGAS_Pin, 0);
	HAL_GPIO_WritePin(TINHIEUKHIGAS2_GPIO_Port, TINHIEUKHIGAS2_Pin, 0);
}
void TrangThaiBinhThuongLua(void)
{
	HAL_GPIO_WritePin(TINHIEULUA_GPIO_Port, TINHIEULUA_Pin, 0);
}




	/*--------------------------------------------1-------------------------------------------------------*/

void TrangThaiNhietDo(void)
{
	HAL_GPIO_WritePin(TINHIEUNHIETDO_GPIO_Port, TINHIEUNHIETDO_Pin, 1);
	HAL_GPIO_WritePin(TINHIEUNHIETDO2_GPIO_Port, TINHIEUNHIETDO2_Pin, 0);
}
void TrangThaiKhoi(void)
{
	HAL_GPIO_WritePin(TINHIEUKHOI_GPIO_Port, TINHIEUKHOI_Pin, 1);
	HAL_GPIO_WritePin(TINHIEUKHOI2_GPIO_Port, TINHIEUKHOI2_Pin, 0);
}
void TrangThaiKhiGas(void)
{
	HAL_GPIO_WritePin(TINHIEUKHIGAS_GPIO_Port, TINHIEUKHIGAS_Pin, 1);
	HAL_GPIO_WritePin(TINHIEUKHIGAS2_GPIO_Port, TINHIEUKHIGAS2_Pin, 0);
}




	/*--------------------------------------------2-------------------------------------------------------*/

void TrangThaiNhietDo2(void)
{
	HAL_GPIO_WritePin(TINHIEUNHIETDO_GPIO_Port, TINHIEUNHIETDO_Pin, 0);
	HAL_GPIO_WritePin(TINHIEUNHIETDO2_GPIO_Port, TINHIEUNHIETDO2_Pin, 1);
}
void TrangThaiKhoi2(void)
{
	HAL_GPIO_WritePin(TINHIEUKHOI_GPIO_Port, TINHIEUKHOI_Pin, 0);
	HAL_GPIO_WritePin(TINHIEUKHOI2_GPIO_Port, TINHIEUKHOI2_Pin, 1);
}
void TrangThaiKhiGas2(void)
{
	HAL_GPIO_WritePin(TINHIEUKHIGAS_GPIO_Port, TINHIEUKHIGAS_Pin, 0);
	HAL_GPIO_WritePin(TINHIEUKHIGAS2_GPIO_Port, TINHIEUKHIGAS2_Pin, 1);
}
void TrangThaiLua(void)
{
	HAL_GPIO_WritePin(TINHIEULUA_GPIO_Port, TINHIEULUA_Pin, 1);
}







/* ---------------------------------------------- GUI NHAN DU LIEU ------------------------------------------------------*/

void ChuyenDuLieu(char *data)
{
	sscanf(data, "s%d %d %d %d\n", &NhietDo, &Khoi, &KhiGas, &Lua);
}
void NhanDuLieuTuSlave(void)
{
	HAL_UART_Receive(&huart1, (uint8_t*) &received_char, 1, HAL_MAX_DELAY);
	if (received_char == 115)
	{
		HAL_UART_Receive(&huart1, (uint8_t*) rx_buffer, sizeof(rx_buffer),
		HAL_MAX_DELAY);
	}
}












/* ---------------------------------------------- HIEN THI ------------------------------------------------------*/

void ModeHienThi(void)
{
	if (Mode == 0)
	{
		HienThiLCD();
	}

	else if (Mode == 1)
	{
		if (ModeFlag == 0)
		{
			ClearScreen();
			ModeFlag = 1;
		}
		if (Mode == 1 && ModeFlag == 1)
		{
			sprintf(arrND, "   %d     ", NhietDo_Nguong1);
			ILI9341_WriteString(30, 50, "NGUONG NHIET 1", Font_11x18,
			ILI9341_BLUE, ILI9341_WHITE);
			ILI9341_WriteString(80, 90, arrND, Font_11x18, ILI9341_BLUE,
			ILI9341_WHITE);

			if (x > 130 && x < 200 && y > 40 && y < 100)
			{
				NhietDo_Nguong1++;
				if (NhietDo_Nguong1 > 150)
				{
					NhietDo_Nguong1 = 0;
				}
			}
			else if (x > 25 && x < 95 && y > 55 && y < 100)
			{
				NhietDo_Nguong1--;
				if (NhietDo_Nguong1 == 0)
				{
					NhietDo_Nguong1 = 150;
				}
			}
			else if (x > 30 && x < 80 && y > 110 && y < 150)
			{
				FlashErase(ADDR_1);
				FlashWrite(NhietDo_Nguong1, ADDR_1);
			}
		}
	}

	else if (Mode == 2)
	{
		if (ModeFlag == 0)
		{
			ClearScreen();
			ModeFlag = 1;
		}
		if (Mode == 2 && ModeFlag == 1)
		{
			sprintf(arrK, "   %d     ", Khoi_Nguong1);
			ILI9341_WriteString(30, 50, "NGUONG KHOI 1", Font_11x18,
			ILI9341_BLUE, ILI9341_WHITE);
			ILI9341_WriteString(80, 90, arrK, Font_11x18, ILI9341_BLUE,
			ILI9341_WHITE);

			if (x > 130 && x < 200 && y > 40 && y < 100)
			{
				Khoi_Nguong1++;
				if (Khoi_Nguong1 > 100)
				{
					Khoi_Nguong1 = 0;
				}
			}

			else if (x > 25 && x < 95 && y > 55 && y < 100)
			{
				Khoi_Nguong1--;
				if (Khoi_Nguong1 == 0)
				{
					Khoi_Nguong1 = 100;
				}
			}
			else if (x > 30 && x < 80 && y > 110 && y < 150)
			{
				FlashErase(ADDR_2);
				FlashWrite(Khoi_Nguong1, ADDR_2);
			}
		}
	}

	else if (Mode == 3)
	{
		if (ModeFlag == 0)
		{
			ClearScreen();
			ModeFlag = 1;
		}
		if (Mode == 3 && ModeFlag == 1)
		{
			sprintf(arrKG, "   %d     ", KhiGas_Nguong1);
			ILI9341_WriteString(30, 50, "CAI DAT KHI GAS 1", Font_11x18,
			ILI9341_BLUE, ILI9341_WHITE);
			ILI9341_WriteString(80, 90, arrKG, Font_11x18, ILI9341_BLUE,
			ILI9341_WHITE);

			if (x > 130 && x < 200 && y > 40 && y < 100)
			{
				KhiGas_Nguong1++;
				if (KhiGas_Nguong1 > 100)
				{
					KhiGas_Nguong1 = 0;
				}
			}

			else if (x > 25 && x < 95 && y > 55 && y < 100)
			{
				KhiGas_Nguong1--;
				if (KhiGas_Nguong1 == 0)
				{
					KhiGas_Nguong1 = 100;
				}
			}
			else if (x > 30 && x < 80 && y > 110 && y < 150)
			{
				FlashErase(ADDR_3);
				FlashWrite(KhiGas_Nguong1, ADDR_3);
			}
		}
	}


	else if (Mode == 4)
	{
		if (ModeFlag == 0)
		{
			ClearScreen();
			ModeFlag = 1;
		}
		if (Mode == 4 && ModeFlag == 1)
		{
			sprintf(arrNND, "   %d     ", NhietDo_Nguong2);
			ILI9341_WriteString(30, 50, "NGUONG NHIET 2", Font_11x18,
			ILI9341_BLUE, ILI9341_WHITE);
			ILI9341_WriteString(80, 90, arrNND, Font_11x18, ILI9341_BLUE,
			ILI9341_WHITE);

			if (x > 130 && x < 200 && y > 40 && y < 100)
			{
				NhietDo_Nguong2++;
				if (NhietDo_Nguong2 > 150)
				{
					NhietDo_Nguong2 = 0;
				}
			}
			else if (x > 25 && x < 95 && y > 55 && y < 100)
			{
				NhietDo_Nguong2--;
				if (NhietDo_Nguong2 == 0)
				{
					NhietDo_Nguong2 = 150;
				}
			}
			else if (x > 30 && x < 80 && y > 110 && y < 150)
			{
				FlashErase(ADDR_5);
				FlashWrite(NhietDo_Nguong2, ADDR_5);
			}
		}
	}

	else if (Mode == 5)
	{
		if (ModeFlag == 0)
		{
			ClearScreen();
			ModeFlag = 1;
		}
		if (Mode == 5 && ModeFlag == 1)
		{
			sprintf(arrNK, "   %d     ", Khoi_Nguong2);
			ILI9341_WriteString(30, 50, "NGUONG KHOI 2", Font_11x18,
			ILI9341_BLUE, ILI9341_WHITE);
			ILI9341_WriteString(80, 90, arrNK, Font_11x18, ILI9341_BLUE,
			ILI9341_WHITE);

			if (x > 130 && x < 200 && y > 40 && y < 100)
			{
				Khoi_Nguong2++;
				if (Khoi_Nguong2 > 100)
				{
					Khoi_Nguong2 = 0;
				}
			}

			else if (x > 25 && x < 95 && y > 55 && y < 100)
			{
				Khoi_Nguong2--;
				if (Khoi_Nguong2 == 0)
				{
					Khoi_Nguong2 = 100;
				}
			}
			else if (x > 30 && x < 80 && y > 110 && y < 150)
			{
				FlashErase(ADDR_6);
				FlashWrite(Khoi_Nguong2, ADDR_6);
			}
		}
	}

	else if (Mode == 6)
	{
		if (ModeFlag == 0)
		{
			ClearScreen();
			ModeFlag = 1;
		}
		if (Mode == 6 && ModeFlag == 1)
		{
			sprintf(arrNKG, "   %d     ", KhiGas_Nguong2);
			ILI9341_WriteString(30, 50, "NGUONG KHI GAS 2", Font_11x18,
			ILI9341_BLUE, ILI9341_WHITE);
			ILI9341_WriteString(80, 90, arrNKG, Font_11x18, ILI9341_BLUE,
			ILI9341_WHITE);

			if (x > 130 && x < 200 && y > 40 && y < 100)
			{
				KhiGas_Nguong2++;
				if (KhiGas_Nguong2 > 100)
				{
					KhiGas_Nguong2 = 0;
				}
			}

			else if (x > 25 && x < 95 && y > 55 && y < 100)
			{
				KhiGas_Nguong2--;
				if (KhiGas_Nguong2 == 0)
				{
					KhiGas_Nguong2 = 100;
				}
			}
			else if (x > 30 && x < 80 && y > 110 && y < 150)
			{
				FlashErase(ADDR_7);
				FlashWrite(KhiGas_Nguong2, ADDR_7);
			}
		}
	}



	else if (Mode == 7)
		{
			if (ModeFlag == 0)
			{
				ClearScreen();
				ModeFlag = 1;
			}
			if (Mode == 7 && ModeFlag == 1)
			{
				sprintf(arrL, "   %d     ", Lua_Nguong1);
				ILI9341_WriteString(30, 50, "NGUONG LUA  ", Font_11x18,
				ILI9341_BLUE, ILI9341_WHITE);
				ILI9341_WriteString(80, 90, arrL, Font_11x18, ILI9341_BLUE,
				ILI9341_WHITE);

				if (x > 130 && x < 200 && y > 40 && y < 100)
				{
					Lua_Nguong1++;
					if (Lua_Nguong1 > 100)
					{
						Lua_Nguong1 = 0;
					}
				}
				else if (x > 25 && x < 95 && y > 55 && y < 100)
				{
					Lua_Nguong1--;
					if (Lua_Nguong1 == 0)
					{
						Lua_Nguong1 = 100;
					}
				}
				else if (x > 30 && x < 80 && y > 110 && y < 150)
				{
					FlashErase(ADDR_4);
					FlashWrite(Lua_Nguong1, ADDR_4);
				}
			}
		}



	else if (Mode == 8)
	{
		if (ModeFlag == 0)
		{
			ClearScreen();
			ModeFlag = 1;
			GiaTriNhietDoLuu = FlashRead(ADDR_13);
			GiaTriKhoiLuu = FlashRead(ADDR_14);
			GiaTriKhiGasLuu = FlashRead(ADDR_15);
			GiaTriLuaLuu = FlashRead(ADDR_16);
			Flash_ReadDate(ADDR_9, &DateND);
			Flash_ReadDate(ADDR_10, &DateK);
			Flash_ReadDate(ADDR_11, &DateKG);
			Flash_ReadDate(ADDR_12, &DateL);
		}
		if (Mode == 8 && ModeFlag == 1)
		{
			ILI9341_WriteString(50, 10, " BO NHO   ", Font_16x26,
			ILI9341_RED,
			ILI9341_WHITE);
			ILI9341_WriteString(10, 50, "NHIET DO : ", Font_11x18, ILI9341_BLUE,
			ILI9341_WHITE);
			ILI9341_WriteInt(130, 50, GiaTriNhietDoLuu, Font_11x18, ILI9341_BLUE,
			ILI9341_WHITE);
			ILI9341_WriteDate(160, 50, DateND, Font_7x10, ILI9341_BLUE, ILI9341_WHITE);
			ILI9341_WriteString(10, 80, "KHOI : ", Font_11x18, ILI9341_GREEN,
			ILI9341_WHITE);
			ILI9341_WriteInt(130, 80, GiaTriKhoiLuu, Font_11x18, ILI9341_BLUE,
			ILI9341_WHITE);
			ILI9341_WriteDate(160, 80, DateK, Font_7x10, ILI9341_BLUE, ILI9341_WHITE);
			ILI9341_WriteString(10, 110, "KHI GAS : ", Font_11x18, ILI9341_MAGENTA,
			ILI9341_WHITE);
			ILI9341_WriteInt(130, 110, GiaTriKhiGasLuu, Font_11x18, ILI9341_BLUE,
			ILI9341_WHITE);
			ILI9341_WriteDate(160, 110, DateKG, Font_7x10, ILI9341_BLUE, ILI9341_WHITE);
			ILI9341_WriteString(10, 140, "LUA : ", Font_11x18, ILI9341_CYAN,
			ILI9341_WHITE);
			ILI9341_WriteInt(130, 140, GiaTriLuaLuu, Font_11x18, ILI9341_BLUE,
			ILI9341_WHITE);
			ILI9341_WriteDate(160, 140, DateL, Font_7x10, ILI9341_BLUE, ILI9341_WHITE);
		}

	}

	if (x > 140 && x < 210 && y > 110 && y < 150)
	{
		ClearScreen();
		ILI9341_WriteString(50, 10, " CAI DAT   ", Font_16x26, ILI9341_RED,
		ILI9341_WHITE);
		Mode = (Mode + 1) % 9;
		ModeFlag = 0;
		while (x > 0)
		{
			Check_Cam_Ung();
		}
	}
}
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

#ifdef  USE_FULL_ASSERT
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
