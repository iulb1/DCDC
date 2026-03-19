/**
 * @file bsp_current.c
 * @author FanXinhao (1023405741@qq.com)
 * @brief ADC转电流、电流转ADC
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
#include "bsp_current.h"

static float g_current_multiple = 0;

void bsp_current_multiple_config(float multiple)
{
    g_current_multiple = multiple;
}

/**
 * @brief ADC转电流 
 * 
 * @param adc 
 * @param current 单位(A)
 * @return bsp_status_type_t 
 */
bsp_status_type_t bsp_current_adc2current(uint16_t adc, float *p_current)
{
    int16_t s_adc = 0;
//    if (0 == g_current_multiple)
//    {
//        return BSP_ERROR;
//    }

    //*p_current = (float)adc * g_multiple;
    //*p_current = ((float)adc * (3.3/4096) - 1.65)*10/0.01f;
    s_adc = adc - 2048;
    *p_current = ((float)s_adc * 0.80566f);   //mv
    //*p_current = (float)adc * 0.80566;  //mv
    //printf("adc = %d\r\n", adc);
    return BSP_OK;
}

/**
 * @brief 电流转ADC
 * 
 * @param current 单位(A)
 * @param adc 
 * @return bsp_status_type_t 
 */
bsp_status_type_t bsp_current_current2adc(float current, uint16_t *p_adc)
{
//    if (0 == g_multiple)
//    {
//        return BSP_ERROR;
//    }

    //*p_adc = (uint16_t)(current / g_multiple);
    

    return BSP_OK;
}

bsp_status_type_t bsp_current_get_port_current(bsp_current_port_t port, float *p_current)
{
    uint16_t adc = 0;
    bsp_status_type_t status = BSP_OK;
    uint16_t adc_channel = 0;

    switch (port)
    {
        case BSP_CURRENT_PORT_X:
            adc_channel = BSP_CURRENT_CHANNEL_X;
            break;
        case BSP_CURRENT_PORT_Y:
            adc_channel = BSP_CURRENT_CHANNEL_Y;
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

    status = bsp_current_adc2current(adc, p_current);
    if (BSP_OK != status)
    {
        return status;
    }

    return BSP_OK;
    
}
