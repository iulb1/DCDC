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
#include "bsp_potentiometer.h"
#include "mid_communication.h"
#include "CircularBuffer.h"
#include "mid_transport_protocol.h"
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
uint8_t rs485_rx_flag = 0, fcan_rx_flag  = 0;
extern DMA_HandleTypeDef hdma_adc4;
CircularBuffer p_rs485_rx_buffer = NULL;
uint8_t test_rec_buffer = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void dma_irq(DMA_HandleTypeDef *_hdma);
extern mid_dp_power_t power;
void test_485(void);
void test_can(void);
void test_current_sample(void);
void test_dac(void);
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
	uint16_t pc = 0, pv = 0;
  float  current_x = 0, current_y = 0;
  uint16_t voltage_x = 0, voltage_y = 0;
  uint16_t adc_value = 0, adc_right_value = 0, adc_current_right = 0, adc_current_left = 0;
	uint16_t frequency = 0;
  alg_pid_data_t pid_data;
  alg_pid_param_t pid_param;
  uint32_t wait = 0;
  uint8_t test_data_array[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
  uint8_t test_data = 0;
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
  MX_DAC1_Init();
  MX_DAC2_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_ADC2_Init();
  MX_LPUART1_UART_Init();
  MX_DAC3_Init();
  /* USER CODE BEGIN 2 */
  OLED_Init();
	OLED_Display_Off();
  OLED_Clear();
  OLED_Display_On();
  bsp_adc_dma_sample_start();
	HAL_Delay(100);
	
	printf("test!\r\n");
	HAL_Delay(500);
  
  p_rs485_rx_buffer = CircularBufferCreate(100);
  HAL_UART_Receive_IT(&hlpuart1, &test_rec_buffer, 1);
  power.direction = MID_DP_DIR_X_IN_Y_OUT;
	//power.direction = MID_DP_DIR_X_OUT_Y_IN;
  power.topology = MID_DP_TP_BUCK;

	//HAL_COMP_Start(&hcomp1);
	//HAL_COMP_Start(&hcomp2);
	//HAL_COMP_Start(&hcomp3);
	//HAL_COMP_Start(&hcomp4);
  //HAL_DMA_RegisterCallback(&hdma_adc4, HAL_DMA_XFER_HALFCPLT_CB_ID, dma_irq);

	__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_B, HRTIM_COMPAREUNIT_1, 1000);  //自举电容充电
	__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_A, HRTIM_COMPAREUNIT_1, 1000);  //自举电容充电
	
  //HAL_ADC_GetValue(&hadc4);
	//__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_B, HRTIM_COMPAREUNIT_1, 13200);
	//__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_A, HRTIM_COMPAREUNIT_1, 24000);	
//  HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, (2.65/3.3)*4096); // 10A
//  HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_2, DAC_ALIGN_12B_R, (0.65/3.3)*4096); //-10A
  HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, (2.65/3.3)*4096);
  HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, (2.65/3.3)*4096);  
  HAL_DAC_SetValue(&hdac3, DAC_CHANNEL_1, DAC_ALIGN_12B_R, (0.65/3.3)*4096);  
  HAL_DAC_SetValue(&hdac3, DAC_CHANNEL_2, DAC_ALIGN_12B_R, (0.65/3.3)*4096);
	
  HAL_DAC_Start(&hdac1, DAC_CHANNEL_1);
  HAL_DAC_Start(&hdac1, DAC_CHANNEL_2);
  HAL_DAC_Start(&hdac3, DAC_CHANNEL_1);
  HAL_DAC_Start(&hdac3, DAC_CHANNEL_2);
	mid_communication_init(MID_COMMU_INTERFACE_OLED_POT);
  //mid_communication_init(MID_COMMU_INTERFACE_UART);

	HAL_Delay(50);
  //HAL_COMP_Start(&hcomp1);
  //HAL_COMP_Start(&hcomp2);
	
	//HAL_Delay(5000);
	ret = HAL_HRTIM_WaveformOutputStart(&hhrtim1, HRTIM_OUTPUT_TA1 | HRTIM_OUTPUT_TA2);
	if (HAL_OK != ret) 
  {
    printf("HAL_HRTIM_WaveformOutputStart!\r\n");
  }
	HAL_HRTIM_WaveformOutputStart(&hhrtim1, HRTIM_OUTPUT_TB1 | HRTIM_OUTPUT_TB2);
	//HAL_HRTIM_WaveformCounterStart_IT(&hhrtim1, HRTIM_TIMERID_MASTER);
  //__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_A, HRTIM_COMPAREUNIT_1, 27200-100);

	
	ret = HAL_HRTIM_WaveformCountStart(&hhrtim1,HRTIM_TIMERID_TIMER_A);
	  if (HAL_OK != ret) 
  {
    printf("HAL_HRTIM_WaveformCounterStart!\r\n");
  }
	HAL_HRTIM_WaveformCountStart_IT(&hhrtim1,HRTIM_TIMERID_TIMER_B);
	HAL_Delay(50);
 
  if ((MID_DP_DIR_X_IN_Y_OUT == power.direction) && (MID_DP_TP_BUCK == power.topology))
  {
		OLED_ShowString(10, 0, "  X In Y Out", 10);
  	__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_B, HRTIM_COMPAREUNIT_1, 10000); //最适合MOS自举升压电容充电		
	  __HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_A, HRTIM_COMPAREUNIT_1, 23000); //自举电容充电	  
  }
  else if ((MID_DP_DIR_X_OUT_Y_IN == power.direction) && (MID_DP_TP_BUCK == power.topology))
  {
		OLED_ShowString(10, 0, "  X Out Y In", 10);
  	__HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_B, HRTIM_COMPAREUNIT_1, 23000); //自举电容充电		
	  __HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_A, HRTIM_COMPAREUNIT_1, 10000); //最适合MOS自举升压电容充电	
  }
  else
  {
    while(1);
  }
	HAL_HRTIM_WaveformCountStart(&hhrtim1,HRTIM_TIMERID_MASTER);
  HAL_Delay(50);
	HAL_COMP_Start(&hcomp1);
  //HAL_COMP_Start(&hcomp4);
  //LL_EXTI_EnableRisingTrig_0_31(COMP_EXTI_LINE_COMP1);
  //LL_EXTI_EnableRisingTrig_0_31(COMP_EXTI_LINE_COMP3);

	extern alg_pid_data_t g_pid_data;
	alg_pid_data_set(&g_pid_data, 1000, 25000, 15000);
  pid_param.pid_Kp = 0.02;
  pid_param.pid_Ki = 0.005;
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
    
    if (wait < HAL_GetTick())
    {
      wait = HAL_GetTick() + 1000;
    #if 1
      printf("voltage X=%d\r\n", power.left_voltage);
      printf("voltage Y=%d\r\n", power.right_voltage);
      printf("current X = %d\r\n", power.left_current);
      printf("current Y = %d\r\n", power.right_current);
			bsp_pot_read(BSP_POT_NUM_CURRENT, &pc);
			bsp_pot_read(BSP_POT_NUM_VOLTAGE, &pv);
			printf("pv=%d,pc=%d\r\n", pv, pc);
      printf("pid_out=%d\r\n", (uint16_t)g_pid_data.m_Out);
      //test_current_sample();   
      //HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
      HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
      HAL_GPIO_TogglePin(LED3_GPIO_Port, LED3_Pin);  
			test_can(); 
			test_485();
      printf("test_data = %d\r\n", test_data);
    #endif
    }
    mid_digital_power_process();
    mid_tp_state_machine();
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
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV6;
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
  
  extern alg_pid_data_t g_pid_data;
  //在该函数内调用PID调整代码
	
  if ((MID_DP_DIR_X_IN_Y_OUT == power.direction) && (MID_DP_TP_BUCK == power.topology))
  {
    if (HRTIM_TIMERINDEX_TIMER_B == TimerIdx)
    {
			//HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
      g_pid_data.m_Fdbk = (float)power.right_voltage;
      if ( ++frequency > 1)
      {
        frequency = 0;
				HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
        alg_pid_control(&g_pid_data);
        HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);
        __HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_B, HRTIM_COMPAREUNIT_1, (uint16_t)g_pid_data.m_Out);

      }
    }
  }
  else if ((MID_DP_DIR_X_OUT_Y_IN == power.direction) && (MID_DP_TP_BUCK == power.topology))
  {
    if (HRTIM_TIMERINDEX_TIMER_A == TimerIdx)
    {
      g_pid_data.m_Fdbk = (float)power.left_voltage;
      if (frequency ++ > 2)
      {
        frequency = 0;
        alg_pid_control(&g_pid_data);
        __HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_A, HRTIM_COMPAREUNIT_1, (uint16_t)g_pid_data.m_Out);
      }      
    }
  }

		//printf("HAL_HRTIMA_RepetitionEventCallback\r\n");

		  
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
  int16_t current = 0;
  bsp_current_get_port_current(BSP_CURRENT_PORT_X, &current);
  printf("current X = %d\r\n", current);
  bsp_current_get_port_current(BSP_CURRENT_PORT_Y, &current);
  printf("current Y = %d\r\n", current);
}

void test_voltage_sample(void)
{
  uint16_t voltage = 0;
  bsp_voltage_get_port_voltage(BSP_VOLTAGE_PORT_X, &voltage);
  printf("voltage X = %d\r\n", voltage);
  bsp_voltage_get_port_voltage(BSP_VOLTAGE_PORT_Y, &voltage);
  printf("voltage Y = %d\r\n", voltage);
}

void test_485(void)
{
  uint8_t rx_str[] = "485 test ok\r\n";
  uint8_t rec_buffer[10] = {0};
  static uint8_t init = 0;
  if (0 == init)
  {
	  HAL_GPIO_WritePin(RS485_RX_EN_GPIO_Port, RS485_RX_EN_Pin, GPIO_PIN_SET);	//RX Enable
	  HAL_UART_Receive_IT(&huart1, rec_buffer, 1);
  }

  if (rs485_rx_flag == 1)
  {
    rs485_rx_flag = 0;
    HAL_GPIO_WritePin(RS485_RX_EN_GPIO_Port, RS485_RX_EN_Pin, GPIO_PIN_RESET);	//TX Enable
    HAL_UART_Transmit(&huart1,(uint8_t *)rx_str,sizeof(rx_str),1000);  
    HAL_Delay(10);
	  HAL_GPIO_WritePin(RS485_RX_EN_GPIO_Port, RS485_RX_EN_Pin, GPIO_PIN_SET);	//RX Enable
	  HAL_UART_Receive_IT(&huart1, rec_buffer, 1);    
  }
}

void test_can(void)
{
  static uint8_t init_flag = 0;
  uint8_t data[8] = {1, 2, 3, 4, 5 ,6, 7, 8};
  FDCAN_TxHeaderTypeDef TxHeader;
  TxHeader.Identifier = 0x1f;
  TxHeader.IdType = FDCAN_STANDARD_ID;
  TxHeader.DataLength = FDCAN_DLC_BYTES_8;
  TxHeader.TxFrameType = FDCAN_DATA_FRAME;
  TxHeader.TxEventFifoControl = FDCAN_NO_TX_EVENTS;

  if (0 == init_flag)
  {
    if (HAL_FDCAN_ActivateNotification(&hfdcan3, FDCAN_IT_RX_FIFO0_NEW_MESSAGE, 0) != HAL_OK)
    {
      Error_Handler();
    }    
    
    HAL_FDCAN_Start(&hfdcan3);
    init_flag = 1;
    
  }
  if (1 == fcan_rx_flag)
  {
    fcan_rx_flag = 0;
    HAL_FDCAN_AddMessageToTxFifoQ(&hfdcan3, &TxHeader, data);
  }
}

void test_dac(void)
{
  HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, (2.65/3.3)*4096);
  HAL_DAC_SetValue(&hdac2, DAC_CHANNEL_1, DAC_ALIGN_12B_R, (0.65/3.3)*4096);
  HAL_DAC_Start(&hdac1, DAC_CHANNEL_1);
  HAL_DAC_Start(&hdac2, DAC_CHANNEL_1);  
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart == &huart1)
  {
      rs485_rx_flag = 1;
  }
  else if (huart == &hlpuart1)
  {
    CircularBufferPush(p_rs485_rx_buffer, &test_rec_buffer, 1);
    HAL_UART_Receive_IT(&hlpuart1, &test_rec_buffer, 1);
  }  
  else
  {

  }
}

void HAL_FDCAN_RxFifo0Callback(FDCAN_HandleTypeDef *hfdcan, uint32_t RxFifo0ITs)
{
  FDCAN_RxHeaderTypeDef RxHeader;
  uint8_t RxData[16]; 

  if((RxFifo0ITs & FDCAN_IT_RX_FIFO0_NEW_MESSAGE) != 0)
  {
    /* Retrieve Rx messages from RX FIFO0 */
    if (HAL_FDCAN_GetRxMessage(hfdcan, FDCAN_RX_FIFO0, &RxHeader, RxData) != HAL_OK)
    {
      Error_Handler();
    }
    fcan_rx_flag = 1;

    /* Compare payload to expected data */

    //if (hfdcan->Instance == FDCAN1)

  }
}

void HAL_COMP_TriggerCallback(COMP_HandleTypeDef *hcomp)
{
  if (hcomp == &hcomp1)
  {
    printf("HAL_COMP_TriggerCallback 1\r\n");
  }

  if (hcomp == &hcomp2)
  {
    printf("HAL_COMP_TriggerCallback 2\r\n");
  }  

  if (hcomp == &hcomp3)
  {
    printf("HAL_COMP_TriggerCallback 3\r\n");
  }  

  if (hcomp == &hcomp4)
  {
    printf("HAL_COMP_TriggerCallback 4\r\n");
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
