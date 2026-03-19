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
#include "stdint.h"
#include "stdlib.h"
#include "mid_communication.h"

//head
#define MID_TP_FRAME_HEAD_F         0xA5
#define MID_TP_FRAME_HEAD_S         0x5A

//type 站在主机的角度，发送数据给从机(开发板)
#define MID_TP_FRAME_TYPE_SET       0x01
#define MID_TP_FRAME_TYPE_GET       0x02
#define MID_TP_FRAME_TYPE_ACK       0x03

//func
#define MID_TP_DATA_FUNC_VOLTAGE    0x01
#define MID_TP_DATA_FUNC_CURRENT    0x02
#define MID_TP_DATA_FUNC_STATUS     0x03

//模式
#define MID_TP_STA_MODE_CV          0x01
#define MID_TP_STA_MODE_CC          0x02

//错误信息
#define MID_TP_STA_ERROR_NONE       0x00

//A5 5A 01 03 01 ff ff 03 //设置当前电压为65535mV
//A5 5A 01 03 01 2E E0 13 //设置当前电压为12000mV
//A5 5A 03 03 01 00 00 07 //回复当前电压为0mV
//A5 5A 03 03 01 2E E0 15 //回复当前电压为12000mV
//A5 5A 01 03 02 0f A0 B5 //设置当前电流为4000mA
//A5 5A 03 03 02 00 00 0A //回复当前电流为0mA
//A5 5A 02 01 03 06//获取当前状态
//A5 5A 03 07 03 01 00 00 00 00 00 0E //回复当前状态

/* 数据帧格式 */
//|head|type|length|payload|check_sum|
//payload->|func|data|
/* 主机发送 */
//MID_TP_FRAME_TYPE_SET+MID_TP_DATA_FUNC_VOLTAGE+电压值2字节 设置电压
//MID_TP_FRAME_TYPE_SET+MID_TP_DATA_FUNC_CURRENT+电流值2字节 设置电流
//MID_TP_FRAME_TYPE_GET+MID_TP_DATA_FUNC_STATUS 获取状态
//获取状态 模式、实际输出电压、实际输出电流、错误信息
/* 从机回应 */
//MID_TP_FRAME_TYPE_ACK+MID_TP_DATA_FUNC_VOLTAGE+电压值2字节 当前设置的电压值
//MID_TP_FRAME_TYPE_ACK+MID_TP_DATA_FUNC_CURRENT+电流值2字节 当前设置的电流值
//MID_TP_FRAME_TYPE_ACK+MID_TP_DATA_FUNC_STATUS+模式1字节+实际电压值2字节(mV)+实际电流值2字节(mA)+错误信息1字节
//两字节的先发高字节

typedef struct 
{
    uint8_t frame_head;                         //0xA5 5A
    uint8_t frame_type;                         //站在主机的角度设置或获取
    uint8_t frame_length;                       //payload的长度
    uint8_t frame_payload[20];                  //payload由func(第一个字节)和data组成
    uint8_t frame_check_sum;                    //frame_type+length+payload的校验和
}mid_tp_frame_format_t;



bsp_status_type_t mid_tp_init(void);
void mid_tp_state_machine(void);
void mid_tp_set_ack_data(mid_commu_data_t *data);
void mid_tp_get_data(mid_commu_data_t *data);




#endif // __MID_TRANSPORT_PROTOCOL_H__