/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "adc.h"
#include "comp.h"
#include "dac.h"
#include "dma.h"
#include "fdcan.h"
#include "hrtim.h"
#include "i2c.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <stdint.h>
#include "bsp_adc.h"
#include "bsp_voltage.h"
#include "bsp_current.h"
#include "alg_pid.h"
#include "bsp_oled.h"
#include "mid_digital_power.h"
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

/* USER CODE BEGIN PV */

extern DMA_HandleTypeDef hdma_adc4;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void dma_irq(DMA_HandleTypeDef *_hdma);
extern mid_dp_power_t power;
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/**
 * @brief adc转电压V
 * 
 * @param adc 
 * @param voltage 
 */
void adc2voltage(uint16_t adc, float *voltage)
{
    *voltage = (float)adc;
    //*voltage = (*voltage * (3.3/4096))/0.051;
    *voltage *= 0.015797f;
}

void voltage2adc(float voltage, uint16_t *adc)
{

		//*adc = (voltage*0.051/(3.3/4096));
		*adc = (voltage/0.015797f);
    
}

/**
 * @brief adc转电流值(A)
 * 
 * @param adc 
 * @param current 
 */
void adc2current(uint16_t adc, float *current)
{
    *current = (float)adc;
    //*voltage = (*voltage * (3.3/4096))/0.051;
    *current = (*current * (3.3/4096) - 1.65)*10/0.01f;
}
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
  HAL_StatusTypeDef ret = 0;
  float  current_x = 0, current_y = 0;
  uint16_t voltage_x = 0, voltage_y = 0;
  uint16_t adc_value = 0, adc_right_value = 0, adc_current_right = 0, adc_current_left = 0;
	uint16_t frequency = 0;
  alg_pid_data_t pid_data;
  alg_pid_param_t pid_param;
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_ADC1_Init();
  MX_ADC3_Init();
  MX_ADC4_Init();
  MX_COMP1_Init();
  MX_COMP2_Init();
  MX_COMP3_Init();
  MX_COMP4_Init();
  MX_FDCAN3_Init();
  MX_HRTIM1_Init();
  MX_LPUART1_UART_Init();
  MX_DAC1_Init();
  MX_DAC2_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_ADC2_Init();
  /* USER CODE BEGIN 2 */
  OLED_Init();
	OLED_Display_Off();
  OLED_Clear();
  OLED_Display_On();

	HAL_Delay(100);
	OLED_ShowString(10, 0, "Digital Power", 16);
	printf("test!\r\n");

	HAL_Delay(500);
  bsp_adc_dma_sample_start();

	//HAL_COMP_Start(&hcomp1);
	//HAL_COMP_Start(&hcomp2);
	//	HAL_COMP_Start(&hcomp3);
	//HAL_COMP_Start(&hcomp4);
  //HAL_DMA_RegisterCallback(&hdma_adc4, HAL_DMA_XFER_HALFCPLT_CB_ID, dma_irq);

  //HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, 2048);
  //HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, 2048);
  //HAL_DAC_Start(&hdac1, DAC_CHANNEL_1);
  //HAL_DAC_Start(&hdac2, DAC_CHANNEL_1);
	

	//HAL_Delay(500);
	__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_B, HRTIM_COMPAREUNIT_1, 1000);  //自举电容充电
	__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_A, HRTIM_COMPAREUNIT_1, 1000);  //自举电容充电
	
  //HAL_ADC_GetValue(&hadc4);
	//__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_B, HRTIM_COMPAREUNIT_1, 13200);
	//__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_A, HRTIM_COMPAREUNIT_1, 24000);	



	ret = HAL_HRTIM_WaveformOutputStart(&hhrtim1, HRTIM_OUTPUT_TA1 | HRTIM_OUTPUT_TA2);
	  if (HAL_OK != ret) 
  {
    printf("HAL_HRTIM_WaveformOutputStart!\r\n");
  }
	HAL_HRTIM_WaveformOutputStart(&hhrtim1, HRTIM_OUTPUT_TB1 | HRTIM_OUTPUT_TB2);
	//HAL_HRTIM_WaveformCounterStart_IT(&hhrtim1, HRTIM_TIMERID_MASTER);
  //__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_A, HRTIM_COMPAREUNIT_1, 27200-100);

	
	ret = HAL_HRTIM_WaveformCountStart_IT(&hhrtim1,HRTIM_TIMERID_TIMER_A);
	  if (HAL_OK != ret) 
  {
    printf("HAL_HRTIM_WaveformCounterStart!\r\n");
  }
	HAL_HRTIM_WaveformCountStart_IT(&hhrtim1,HRTIM_TIMERID_TIMER_B);
	HAL_Delay(50);

  //buck 右边输出左边输入
  //HRTIM_TIMERINDEX_TIMER_A 右边
  //HRTIM_TIMERINDEX_TIMER_B 左边
	__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_B, HRTIM_COMPAREUNIT_1, 10000); //最适合MOS自举升压电容充电		
	__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_A, HRTIM_COMPAREUNIT_1, 23000); //自举电容充电	

	//boost 右边输出左边输入
  //HRTIM_TIMERINDEX_TIMER_A 右边
  //HRTIM_TIMERINDEX_TIMER_B 左边	
	//__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_A, HRTIM_COMPAREUNIT_1, 20000); //自举电容充电
	//__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_B, HRTIM_COMPAREUNIT_1, 25000); //25000最适合MOS自举升压电容充电		
  HAL_Delay(50);
	
  pid_data.m_Max = 25000;
  pid_data.m_Min = 1000;
  pid_data.m_Ref = 635; //期望输出的电压
	extern alg_pid_data_t g_pid_data;
	alg_pid_data_set(&g_pid_data, 1000, 25000, 12000);
  pid_param.pid_Kp = 0.7;
  pid_param.pid_Ki = 0.15;
  pid_param.pid_Kd = 0;
  pid_param.pid_Ks = 0;
  alg_pid_parameter_set(&pid_param);
  //pid_data.m_Ref = adc_right_value;
	  mid_digital_init();
		HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
		HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
		HAL_GPIO_TogglePin(LED3_GPIO_Port, LED3_Pin);	
    bsp_voltage_multiple_config(16.603);  //mv
    //bsp_current_multiple_config();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    
    mid_digital_power_process();

#if 1
		HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
		HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
		HAL_GPIO_TogglePin(LED3_GPIO_Port, LED3_Pin);
#endif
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

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV2;
  RCC_OscInitStruct.PLL.PLLN = 85;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
  HAL_RCC_MCOConfig(RCC_MCO_PG10, RCC_MCO1SOURCE_SYSCLK, RCC_MCODIV_1);
}

/* USER CODE BEGIN 4 */
int fputc(int ch, FILE * f)
{
  HAL_UART_Transmit(&hlpuart1,(uint8_t *)&ch,1,1000);
  //HAL_UART_Transmit(&huart1,(uint8_t *)&ch,1,1000);
  return ch;
}




void HAL_HRTIM_Compare1EventCallback(HRTIM_HandleTypeDef * hhrtim,
                                              uint32_t TimerIdx)
{
  printf("HAL_HRTIM_Compare1EventCallback\r\n");
}
void HAL_HRTIM_RegistersUpdateCallback(HRTIM_HandleTypeDef *hhrtim,
                                              uint32_t TimerIdx)
{
  printf("HAL_HRTIM_RegistersUpdateCallback\r\n");
}               

/**
 * @brief 发生重载事件时会回调该函数
 * TIMER_A  左边
 * TIMER_B  右边
 * @param hhrtim 
 * @param TimerIdx 
 */
void HAL_HRTIM_RepetitionEventCallback(HRTIM_HandleTypeDef *hhrtim,
                                              uint32_t TimerIdx)
{
  static uint16_t  frequency = 0;
  
  extern alg_pid_data_t g_pid_data;;
  //在该函数内调用PID调整代码
	if (HRTIM_TIMERINDEX_TIMER_A == TimerIdx)
  {

  }
		//printf("HAL_HRTIMA_RepetitionEventCallback\r\n");
	if (HRTIM_TIMERINDEX_TIMER_B == TimerIdx)
  {
		g_pid_data.m_Fdbk = (float)power.right_voltage;
    if (frequency ++ > 100)
		{
			frequency = 0;
      alg_pid_control(&g_pid_data);
      __HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_B, HRTIM_COMPAREUNIT_1, (uint16_t)g_pid_data.m_Out);
		}
  }
		  
}                                        

void HAL_HRTIM_Output1SetCallback(HRTIM_HandleTypeDef *hhrtim,
                                         uint32_t TimerIdx)
{
  printf("HAL_HRTIM_Output1SetCallback\r\n");
}                       

void HAL_HRTIM_ErrorCallback(HRTIM_HandleTypeDef *hhrtim)
{
  printf("HAL_HRTIM_ErrorCallback\r\n");
}

void test_current_sample(void)
{
  float current = 0;
  bsp_current_get_port_current(BSP_CURRENT_PORT_X, &current);
  printf("current X = %f\r\n", current);
  bsp_current_get_port_current(BSP_CURRENT_PORT_Y, &current);
  printf("current Y = %f\r\n", current);
}

void test_voltage_sample(void)
{
  uint16_t voltage = 0;
  bsp_voltage_get_port_voltage(BSP_VOLTAGE_PORT_X, &voltage);
  printf("voltage X = %d\r\n", voltage);
  bsp_voltage_get_port_voltage(BSP_VOLTAGE_PORT_Y, &voltage);
  printf("voltage Y = %d\r\n", voltage);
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
