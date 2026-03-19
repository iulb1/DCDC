/**
 * @file bsp_potentiometer.h
 * @author FanXinhao (1023405741@qq.com)
 * @brief 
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
#ifndef __BSP_POT_H__
#define __BSP_POT_H__
#include "stdint.h"
#include "bsp_def.h"


#define BSP_POT_NUM_VOLTAGE 1
#define BSP_POT_NUM_CURRENT 2

/**
 * @brief 该值为电位器经过电阻分压后能够读取到的最大值
 * 
 */
#define BSP_POT_MAX_ADC_VALUE 4096.0f


bsp_status_type_t bsp_pot_init(void);
bsp_status_type_t bsp_pot_read(uint8_t num, uint16_t *value);


#endif // __BSP_POT_H__
