/**
 * @file bsp_voltage.c
 * @author FanXinhao (1023405741@qq.com)
 * @brief 该文件主要用于将adc值转换为电压值、电压转换为ADC
 * @version 0.1
 * @date 2023-09-25
 * 
 * @copyright Copyright (c) 2023
 * 
 * @history
 * <table>
 * <tr><th>Date       <th>Version <th>Author    <th>Description
 * <tr><td>2023-09-25 <td>V0.1    <td>FanXinhao <td>
 * </table>
 */
#include "bsp_voltage.h"
#include "bsp_adc.h"

float g_multiple = 0;

//*voltage = (*voltage * (3.3/4096))/0.051;     旧的参数
//*voltage = (*voltage * (3.3/4096))/0.048525;  最新的参数
void bsp_voltage_multiple_config(float multiple)
{
    g_multiple = multiple;
}

/**
 * @brief 电压转换为ADC
 * 
 * @param p_volatile 
 * @param p_adc 
 * @return bsp_status_type_t 
 */
bsp_status_type_t bsp_voltage_voltage2adc(uint16_t voltage , uint16_t *p_adc)
{
    if (0 == g_multiple)
    {
        return BSP_NOT_INIT;
    }

    *p_adc = (uint16_t)(voltage / g_multiple);

    return BSP_OK;
}

/**
 * @brief ADC转换为电压
 * 
 * @param adc 
 * @param p_voltage 
 * @return bsp_status_type_t 
 */
inline bsp_status_type_t bsp_voltage_adc2voltage(uint16_t adc, uint16_t *p_voltage)
{
    if (0 == g_multiple)
    {
        return BSP_NOT_INIT;
    }

    *p_voltage = (float)adc * g_multiple;

    return BSP_OK;
}

/**
 * @brief 获取端口的电压
 * 
 * @param p_voltage 单位mv
 * @return bsp_status_type_t 
 */
bsp_status_type_t bsp_voltage_get_port_voltage(bsp_voltage_port_t port, uint16_t *p_voltage)
{
    uint16_t adc = 0;
    bsp_status_type_t status = BSP_OK;
    uint16_t adc_channel = 0;

    switch (port)
    {
        case BSP_VOLTAGE_PORT_X:
            adc_channel = BSP_VOLTAGE_CHANNEL_X;
            break;
        case BSP_VOLTAGE_PORT_Y:
            adc_channel = BSP_VOLTAGE_CHANNEL_Y;
            break;   
        default:
            return BSP_ERROR;
            break;
    }
    
    status = bsp_adc_read_data(adc_channel, &adc);
    if (BSP_OK != status)
    {
        return status;
    }

    status = bsp_voltage_adc2voltage(adc, p_voltage);
    if (BSP_OK != status)
    {
        return status;
    }

    return BSP_OK;
    
}