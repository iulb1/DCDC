/**
 * @file bsp_def.h
 * @author FanXinhao (1023405741@qq.com)
 * @brief 提供bsp中通用的定义
 * @version 0.1
 * @date 2023-09-18
 * 
 * @copyright Copyright (c) 2023
 * 
 * @history
 * <table>
 * <tr><th>Date       <th>Version <th>Author    <th>Description
 * <tr><td>2023-09-18 <td>V0.1    <td>FanXinhao <td>
 * </table>
 */
#ifndef __BSP_DEF_H__
#define __BSP_DEF_H__

typedef enum
{
  BSP_OK       = 0x00U,
  BSP_ERROR    = 0x01U,
  BSP_BUSY     = 0x02U,
  BSP_TIMEOUT  = 0x03U,
  BSP_NOT_INIT = 0x04U,
} bsp_status_type_t;


#endif // !__BSP_DEF_H__
