/**
 * @file drv_adc.h
 * @author FanXinhao (1023405741@qq.com)
 * @brief 为上层提供采集到的ADC值
 * @version 0.1
 * @date 2023-09-14
 * 
 * @copyright Copyright (c) 2023
 * 
 * @history
 * <table>
 * <tr><th>Date       <th>Version <th>Author    <th>Description
 * <tr><td>2023-09-14 <td>V0.1    <td>FanXinhao <td>
 * </table>
 */
#ifndef __BSP_ADC_H__
#define __BSP_ADC_H__

#include <stdint.h>
#include "adc.h"
#include "bsp_def.h"
/**
 * @brief ADC定义
 * 
 */
#define BSP_ADC_ADC1    1
#define BSP_ADC_ADC2    2
#define BSP_ADC_ADC3    3
#define BSP_ADC_ADC4    4

/**
 * @brief 通道定义
 * 
 */
#define BSP_ADC_CHANNEL3    3
#define BSP_ADC_CHANNEL4    4
#define BSP_ADC_CHANNEL5    5
#define BSP_ADC_CHANNEL7    7
#define BSP_ADC_CHANNEL15   15
/**
 * @brief ADC+通道定义
 * 
 */
#define BSP_ADC_CHANNEL_ADC1_CH3    (BSP_ADC_ADC1<<0 | BSP_ADC_CHANNEL3<<8)      //ADC_POTETOMETER_CURRENT
#define BSP_ADC_CHANNEL_ADC1_CH15   (BSP_ADC_ADC1<<0 | BSP_ADC_CHANNEL15<<8)     //ADC_CMP_CURRENT_D_X

#define BSP_ADC_CHANNEL_ADC2_CH7    (BSP_ADC_ADC2<<0 | BSP_ADC_CHANNEL7<<8)      //ADC_CMP_CURRENT_D_Y

#define BSP_ADC_CHANNEL_ADC3_CH5    (BSP_ADC_ADC3<<0 | BSP_ADC_CHANNEL5<<8)      //ADC_TEMP

#define BSP_ADC_CHANNEL_ADC4_CH3    (BSP_ADC_ADC4<<0 | BSP_ADC_CHANNEL3<<8)      //ADC_VOLTAGE_Y
#define BSP_ADC_CHANNEL_ADC4_CH4    (BSP_ADC_ADC4<<0 | BSP_ADC_CHANNEL4<<8)      //ADC_VOLTAGE_X
#define BSP_ADC_CHANNEL_ADC4_CH5    (BSP_ADC_ADC4<<0 | BSP_ADC_CHANNEL5<<8)      //ADC_POTETOMETER_VOLTAGE


typedef struct
{
    uint16_t adc_channel;
    uint16_t data;
}bsp_adc_channels_t;

#define BSP_ADC_GET_ADC(ADC_CHANNEL)        (ADC_CHANNEL & 0xff)
#define BSP_ADC_GET_CHANNEL(ADC_CHANNEL)    ((ADC_CHANNEL>>8) & 0xff)

bsp_status_type_t bsp_adc_dma_sample_start(void);
void bsp_adc_dma_sample_stop(void);
bsp_status_type_t  bsp_adc_read_data(uint16_t adc_channel, uint16_t *data);
//int drv_adc_sample_using_dma_start(uint16_t channel, uint16_t *data);
int bsp_adc_sample_using_irq_start(uint16_t adc_channel, uint16_t *data);

//在irq中断函数中调用
void bsp_adc_irq_handle(uint16_t adc_channel);


#endif // !__BSP_ADC_H__
