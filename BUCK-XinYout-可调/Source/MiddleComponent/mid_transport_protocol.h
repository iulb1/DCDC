/**
 * @file mid_transport_protocol.h
 * @author FanXinhao (1023405741@qq.com)
 * @brief 与上位机通信使用的协议
 * @version 0.1
 * @date 2023-10-24
 * 
 * @copyright Copyright (c) 2023
 * 
 * @history
 * <table>
 * <tr><th>Date       <th>Version <th>Author    <th>Description
 * <tr><td>2023-10-24 <td>V0.1    <td>FanXinhao <td>
 * </table>
 */
#ifndef __MID_TRANSPORT_PROTOCOL_H__
#define __MID_TRANSPORT_PROTOCOL_H__

#include <stdint.h>
#include "bsp_def.h"

#define MID_TP_FRAME_HEAD 0x55

#define MID_TP_FRAME_TYPE_SET 0x01
#define MID_TP_FRAME_TYPE_GET 0x02


typedef struct 
{
    uint8_t frame_head;
    uint8_t frame_type;
    uint8_t frame_length;
    uint16_t frame_data;
    uint8_t frame_check_sum;
}mid_tp_frame_format_t;


bsp_status_type_t mid_tp_init(void);







#endif // __MID_TRANSPORT_PROTOCOL_H__