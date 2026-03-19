#include "mid_communication.h"
#include <stdint.h>
#include <stdio.h>
#include "bsp_oled.h"
#include "bsp_potentiometer.h"
#include "mid_transport_protocol.h"

static uint16_t g_communication_interface = 0;

__weak bsp_status_type_t mid_communication_uart_init(void) //后期该函数可以修改为modbus初始化函数
{
    mid_tp_init();
    return BSP_OK;
}

__weak bsp_status_type_t mid_communication_oled_pot_init(void)
{
    //OLED_Clear();
    //OLED_ShowString(10, 0, "Digital Power", 16);
    OLED_ShowString(0, 2, "mode: C.V", 0);
    OLED_ShowString(0, 4, "c_V: 00.00 V", 0);
    OLED_ShowString(0, 5, "c_C: 00.00 A", 0);
    
    OLED_ShowString(0, 6, "t_V: 00.00 V", 0);
    OLED_ShowString(0, 7, "t_C: 00.00 A", 0);	
    return BSP_OK;
}

bsp_status_type_t mid_communication_uart_send(mid_commu_data_t *commu_data)
{
    mid_tp_set_ack_data(commu_data);

    return BSP_OK;
}

__weak bsp_status_type_t mid_communication_uart_receive(mid_commu_data_t *commu_data)
{
    mid_tp_get_data(commu_data);
    
    return BSP_OK;
}

/**
 * @brief 将数据通过oled显示出来
 * 
 * @param commu_data 
 * @return  bsp_status_type_t
 */
__weak bsp_status_type_t mid_communication_oled_pot_send(mid_commu_data_t *commu_data)
{   
    static float last_t_v = 0, last_c_v = 0, last_t_c = 0, last_c_c = 0;
		static uint16_t i = 0;
    float curr_t_v = 0, curr_c_v = 0, curr_t_c = 0, curr_c_c = 0;
    uint8_t str[10] = {0};

    if (i > 20000)
    {

        i = 0;
        //decoding
        curr_t_v = commu_data->target_voltage/1000.0f;
        curr_c_v = commu_data->current_voltage/1000.0f;
        curr_t_c = commu_data->target_current/1000.0f;
        curr_c_c = commu_data->current_current/1000.0f;
    

        if (last_c_v != curr_c_v)
        {
            last_c_v = curr_c_v;
            sprintf((char *)str, "%.2f", curr_c_v);
            OLED_ShowString(40, 4,str,0);
        }

        if (last_c_c != curr_c_c)
        {
            last_c_c = curr_c_c;
            sprintf((char *)str, "%.2f", curr_c_c);
            OLED_ShowString(40, 5,str,0);
        }

        if (last_t_v != curr_t_v)
        {
            last_t_v = curr_t_v;
            sprintf((char *)str, "%.2f", curr_t_v);
            OLED_ShowString(40, 6,str,0);
//                printf("curr_t_v = %d\r\n",commu_data->target_voltage);
        }

        if (last_t_c != curr_t_c)
        {
            last_t_c = curr_t_c;
            sprintf((char *)str, "%.2f", curr_t_c);
            OLED_ShowString(40, 7,str,0);
//                printf("curr_t_c");
        }
    }
    else
    {
        i++;
    }
    return BSP_OK;
}

__weak bsp_status_type_t mid_communication_oled_pot_receive(mid_commu_data_t *commu_data)
{
    uint16_t voltage = 0, current = 0;
    bsp_pot_read(BSP_POT_NUM_VOLTAGE, &voltage);
    bsp_pot_read(BSP_POT_NUM_CURRENT, &current);

    voltage = 12000 + voltage*100;
    current = current/2 * 100;
    //voltage = (((float)voltage/1000.0f)*MID_COMMU_MAX_VOLTAGE);
    //current = (((float)current/1000.0f)*MID_COMMU_MAX_CURRENT);

    //coding     
    commu_data->target_voltage = voltage;
    commu_data->target_current = current;

    return BSP_OK;
}

bsp_status_type_t mid_communication_init(uint8_t interface)
{
    bsp_status_type_t ret = BSP_ERROR;

    g_communication_interface = interface;

    if (interface == MID_COMMU_INTERFACE_UART)
    {
        ret = mid_communication_uart_init();
        if (ret != BSP_OK)
        {
            return BSP_ERROR;
        }
    }

    if (interface == MID_COMMU_INTERFACE_OLED_POT)
    {
        ret = mid_communication_oled_pot_init();
        if (ret != BSP_OK)
        {
            return BSP_ERROR;
        }        
    }
    else
    {
        return BSP_ERROR;
    }
}

/**
 * @brief 发送数据到通信模块，进一步由通信模块将数据发出
 * 
 * @param commu_data 数据内容
 * @return bsp_status_type_t 
 */
bsp_status_type_t mid_communication_send(mid_commu_data_t *commu_data)
{
    bsp_status_type_t ret = BSP_ERROR;

    if (g_communication_interface == MID_COMMU_INTERFACE_UART)
    {
        ret = mid_communication_uart_send(commu_data);
        if (ret != BSP_OK)
        {
            return BSP_ERROR;
        }        
    }
    
    if (g_communication_interface == MID_COMMU_INTERFACE_OLED_POT)
    {
        ret = mid_communication_oled_pot_send(commu_data);
        if (ret != BSP_OK)
        {
            return BSP_ERROR;
        }        
    }

    return BSP_ERROR;
}


bsp_status_type_t mid_communication_receive(mid_commu_data_t *commu_data)
{
    bsp_status_type_t ret = BSP_ERROR;
    
    if (g_communication_interface == MID_COMMU_INTERFACE_UART)
    {
        ret = mid_communication_uart_receive(commu_data);
        if (ret != BSP_OK)
        {
            return BSP_ERROR;
        }        
    }
    
    if (g_communication_interface == MID_COMMU_INTERFACE_OLED_POT)
    {
        ret = mid_communication_oled_pot_receive(commu_data);
        if (ret != BSP_OK)
        {
            return BSP_ERROR;
        }        
    }

    return BSP_ERROR;
}

