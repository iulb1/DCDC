/**
 * @file mid_communication.h
 * @author FanXinhao (1023405741@qq.com)
 * @brief 提供通信接口，可以使用oled+电位器或者串口或者全选
 * @version 0.1
 * @date 2023-10-23
 * 
 * @copyright Copyright (c) 2023
 * 
 * @history
 * <table>
 * <tr><th>Date       <th>Version <th>Author    <th>Description
 * <tr><td>2023-10-23 <td>V0.1    <td>FanXinhao <td>
 * </table>
 */
#ifndef __MID_COMMU_H__
#define __MID_COMMU_H__

#include "bsp_def.h"
#include "stdint.h"


/**
 * @brief 能接收最大的电压和电流
 *        单位分别为mV和mA
 * 
 */
#define MID_COMMU_MAX_VOLTAGE   48000
#define MID_COMMU_MAX_CURRENT   5000

#define MID_COMMU_INTERFACE_OLED_POT (1<<0)
#define MID_COMMU_INTERFACE_UART     (1<<1)

typedef struct 
{
    uint16_t current_voltage;
    uint16_t current_current;
    uint16_t target_voltage;
    uint16_t target_current;
    //可以添加模式以及错误信息
}mid_commu_data_t;


bsp_status_type_t mid_communication_init(uint8_t interface);
bsp_status_type_t mid_communication_send(mid_commu_data_t *data);
bsp_status_type_t mid_communication_receive(mid_commu_data_t *data);


#endif // !__MID_COMMU_H__
