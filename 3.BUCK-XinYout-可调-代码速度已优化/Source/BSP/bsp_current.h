#ifndef __BSP_CURRENT_H__
#define __BSP_CURRENT_H__

#include <stdint.h>
#include "bsp_def.h"
#include "bsp_adc.h"

#define BSP_CURRENT_CHANNEL_X BSP_ADC_CHANNEL_ADC1_CH15
#define BSP_CURRENT_CHANNEL_Y BSP_ADC_CHANNEL_ADC2_CH7

typedef enum{
    BSP_CURRENT_PORT_X = 0,
    BSP_CURRENT_PORT_Y,
}bsp_current_port_t;

void bsp_current_multiple_config(float multiple);
bsp_status_type_t bsp_current_adc2current(uint16_t adc, int16_t *p_current);
bsp_status_type_t bsp_current_current2adc(float current, int16_t *p_adc);
bsp_status_type_t bsp_current_get_port_current(bsp_current_port_t port, int16_t *p_current);

#endif // !__BSP_CURRENT_H__
