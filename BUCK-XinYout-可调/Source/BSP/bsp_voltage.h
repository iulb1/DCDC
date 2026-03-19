#ifndef __BSP_VOLTAGE_H__
#define __BSP_VOLTAGE_H__
#include <stdint.h>
#include "bsp_def.h"

#define BSP_VOLTAGE_CHANNEL_X   BSP_ADC_CHANNEL_ADC4_CH4
#define BSP_VOLTAGE_CHANNEL_Y   BSP_ADC_CHANNEL_ADC4_CH3

typedef enum
{
    BSP_VOLTAGE_PORT_X = 0,
    BSP_VOLTAGE_PORT_Y,
}bsp_voltage_port_t;

void bsp_voltage_multiple_config(float multiple);
bsp_status_type_t bsp_voltage_voltage2adc(uint16_t voltage, uint16_t *p_adc);
bsp_status_type_t bsp_voltage_adc2voltage(uint16_t adc, uint16_t *p_voltage);
bsp_status_type_t bsp_voltage_get_port_voltage(bsp_voltage_port_t port, uint16_t *p_voltage);


#endif // !__BSP_VOLTAGE_H__
