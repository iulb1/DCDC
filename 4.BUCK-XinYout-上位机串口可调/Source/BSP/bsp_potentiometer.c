#include "bsp_potentiometer.h"
#include "bsp_adc.h"

bsp_status_type_t bsp_pot_init(void)
{
    return BSP_OK;
}

/**
 * @brief 读取电位器的值，以分母为100的分子返回，范围0-100
 * 
 * @param num 电位器的编号
 * @param value 0-100
 * @return bsp_status_type_t 
 */
bsp_status_type_t bsp_pot_read(uint8_t num, uint16_t *value)
{
    bsp_status_type_t ret = BSP_ERROR;
    uint16_t adc_channel = 0;

    switch (num)
    {
			case BSP_POT_NUM_VOLTAGE:
					adc_channel = BSP_ADC_CHANNEL_ADC1_CH3;
			break;
			case BSP_POT_NUM_CURRENT:
					adc_channel = BSP_ADC_CHANNEL_ADC4_CH5;
			break;    
			default:
					return BSP_ERROR;
			break;
    }
    ret = bsp_adc_read_data(adc_channel, value);
    //根据电路设计，value最大为2521，最小为0
    if (*value > 2500)
    {
        *value = 2500;
    }
   *value = (((float)*value/BSP_POT_MAX_ADC_VALUE)*100.0f);
    return ret;
}
