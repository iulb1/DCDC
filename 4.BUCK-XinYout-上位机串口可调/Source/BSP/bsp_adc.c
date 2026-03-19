#include "bsp_adc.h"
#include "main.h"
#include <stdio.h>

#define LPF_Calc(Xin, Yout) (((Yout)>>1)+((Yout)>>2)+((Xin)>>2))  //Xn:in; Yn:out

uint16_t g_adc_data_arrary[6][16] = {0};
uint16_t g_adc4_data_array[3] = {0};
uint16_t g_adc1_data_array[3] = {0};
uint16_t g_adc2_data_array[1] = {0};
uint16_t g_adc_filter = 0;

bsp_status_type_t bsp_adc_dma_sample_start(void)
{
  HAL_StatusTypeDef ret = 0;
  ret = HAL_ADCEx_Calibration_Start(&hadc4, ADC_SINGLE_ENDED);
  if (ret != HAL_OK)
  {
    return BSP_ERROR;
  }
  ret = HAL_ADC_Start_DMA(&hadc4, (uint32_t *)g_adc4_data_array, 3);
  if (HAL_OK != ret)
  {
    printf("HAL_ERROR!\r\n");
  }
  ret = HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);
  if (ret != HAL_OK)
  {
    return BSP_ERROR;
  }
  ret = HAL_ADC_Start_DMA(&hadc1, (uint32_t *)g_adc1_data_array, 2);
  if (HAL_OK != ret)
  {
    printf("HAL_ERROR!\r\n");
  }  
	
  ret = HAL_ADCEx_Calibration_Start(&hadc2, ADC_SINGLE_ENDED);
  if (ret != HAL_OK)
  {
    return BSP_ERROR;
  }
  ret = HAL_ADC_Start_DMA(&hadc2, (uint32_t *)g_adc2_data_array, 1);
  if (HAL_OK != ret)
  {
    printf("HAL_ERROR!\r\n");
  }    
  return BSP_OK;
}

void bsp_adc_dma_sample_stop()
{
  HAL_ADC_Stop_DMA(&hadc1);
}

bsp_status_type_t bsp_adc_read_data(uint16_t adc_channel, int16_t *data)
{
  *data = g_adc_data_arrary[BSP_ADC_GET_ADC(adc_channel)][BSP_ADC_GET_CHANNEL(adc_channel)];
  return BSP_OK;
}

void bsp_adc_irq_handle(uint16_t channel)
{
  uint16_t data;

  // 读取数据

  g_adc_data_arrary[channel & 0xff][(channel >> 8) & 0xff] = data;
}
//        ready_flag_adc4 = 1;

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
  static uint16_t filter[4] = {0};
  if (&hadc4 == hadc)
  {
    HAL_ADC_Stop_DMA(&hadc4);
    //此处读取顺序取决于初始化规则通道的顺序
    // 3->4->5
    //g_adc_data_arrary[BSP_ADC_ADC4][BSP_ADC_CHANNEL3] = g_adc4_data_array[0];
    g_adc_data_arrary[BSP_ADC_ADC4][BSP_ADC_CHANNEL4] = g_adc4_data_array[1];
    g_adc_data_arrary[BSP_ADC_ADC4][BSP_ADC_CHANNEL5] = g_adc4_data_array[2];
    
    filter[0] = filter[1];
    filter[1] = filter[2];
    filter[2] = filter[3];
    filter[3] = g_adc4_data_array[0]; 
		
    g_adc_data_arrary[BSP_ADC_ADC4][BSP_ADC_CHANNEL3] = (filter[0] + filter[1] + filter[2] + filter[3])>>2;
    g_adc_filter = g_adc_data_arrary[BSP_ADC_ADC4][BSP_ADC_CHANNEL3];
    //g_adc_data_arrary[BSP_ADC_ADC4][BSP_ADC_CHANNEL3] = LPF_Calc(g_adc_data_arrary[BSP_ADC_ADC4][BSP_ADC_CHANNEL3], g_adc_filter);
    HAL_ADC_Start_DMA(&hadc4, (uint32_t *)g_adc4_data_array, 3);
  }  
  else if (&hadc1 == hadc)
  {
    HAL_ADC_Stop_DMA(&hadc1);
    g_adc_data_arrary[BSP_ADC_ADC1][BSP_ADC_CHANNEL15]  = g_adc1_data_array[0];
    g_adc_data_arrary[BSP_ADC_ADC1][BSP_ADC_CHANNEL3] = g_adc1_data_array[1]; 

//    printf("g_adc1_data_array[0] = %d\r\n", g_adc1_data_array[0]);
//    printf("g_adc1_data_array[1] = %d\r\n", g_adc1_data_array[1]);
//    printf("g_adc1_data_array[2] = %d\r\n", g_adc1_data_array[2]);
    //HAL_ADC_Stop_DMA(&hadc1);
    HAL_ADC_Start_DMA(&hadc1, (uint32_t *)g_adc1_data_array, 2);
  }
  else if (&hadc2 == hadc)
  {
		HAL_ADC_Stop_DMA(&hadc2);	//研究为什么不配置为continue需要增加这句，否则无法正常工作
    g_adc_data_arrary[BSP_ADC_ADC2][BSP_ADC_CHANNEL7]  = g_adc2_data_array[0];
    HAL_ADC_Start_DMA(&hadc2, (uint32_t *)g_adc2_data_array, 1);
  }  
  else
  {
    printf("HAL_ADC_ConvCpltCallback error!\r\n");
  }
}