#include "main.h"
#include "mid_digital_power.h"
#include "alg_pid.h"
#include "bsp_adc.h"
#include "mid_communication.h"
#include "bsp_voltage.h"
#include "bsp_current.h"
#include "stdio.h"
#include "mid_communication.h"

extern HRTIM_HandleTypeDef hhrtim1;
mid_dp_power_t power;

CCMSRAM alg_pid_data_t g_pid_data;
mid_commu_data_t commu_data;


void mid_digital_bootstrap_cap_charge_start(void)
{
    __HAL_HRTIM_SETCOMPARE(&hhrtim1, HRTIM_TIMERINDEX_TIMER_B, HRTIM_COMPAREUNIT_1, 1000);  //自举电容充电
	HAL_HRTIM_WaveformOutputStart(&hhrtim1, HRTIM_OUTPUT_TA1 | HRTIM_OUTPUT_TA2);  
}

void mid_digital_bootstrap_cap_charge_stop(void)
{
    HAL_HRTIM_WaveformOutputStop(&hhrtim1, HRTIM_OUTPUT_TA1 | HRTIM_OUTPUT_TA2);
}

void mid_digital_switch_mosfet_start(void)
{
    HAL_HRTIM_WaveformOutputStart(&hhrtim1, HRTIM_OUTPUT_TB1 | HRTIM_OUTPUT_TB2);
    HAL_HRTIM_WaveformCountStart_IT(&hhrtim1,HRTIM_TIMERID_TIMER_A);
}

void mid_digital_switch_mosfet_stop(void)
{
    HAL_HRTIM_WaveformOutputStop(&hhrtim1, HRTIM_OUTPUT_TB1 | HRTIM_OUTPUT_TB2);
    HAL_HRTIM_WaveformCountStop_IT(&hhrtim1,HRTIM_TIMERID_TIMER_A);
}

/**
 * @brief adc转电压mV
 * 
 * @param adc 
 * @param voltage 
 */
void adc2voltage2(uint16_t adc, uint16_t *voltage)
{
    //*voltage = (*voltage * (3.3/4096))/51;
    *voltage = (uint16_t)((float)adc/15.797f);
}

inline void mid_digital_get_left_voltage(uint16_t *voltage)
{
    bsp_voltage_get_port_voltage(BSP_VOLTAGE_PORT_X, voltage);
}

inline void mid_digital_get_right_voltage(uint16_t *voltage)
{
    bsp_voltage_get_port_voltage(BSP_VOLTAGE_PORT_Y, voltage);
}

inline void mid_digital_get_left_current(int16_t *current)
{
    bsp_current_get_port_current(BSP_CURRENT_PORT_X, current);
}

inline void mid_digital_get_right_current(int16_t *current)
{
    bsp_current_get_port_current(BSP_CURRENT_PORT_Y, current);
}

void mid_digital_init(void)
{
    //power.state = MID_DP_STA_INIT; 为了测试，所以暂时由MID_DP_STA_RUN开始
    power.state = MID_DP_STA_RUN;
    power.fault = MID_DP_FAULT_NO_ERROR;
}

void mid_digital_power_process(void)
{
    
	static int i = 0, count = 0;
    switch (power.state)
    {
        case MID_DP_STA_IDLE:
            ;
        break;
        case MID_DP_STA_INIT:   //初始化算法参数 MOS自检测
            mid_digital_bootstrap_cap_charge_stop();
            mid_digital_switch_mosfet_stop();
            bsp_adc_dma_sample_stop();
            bsp_adc_dma_sample_start();
            alg_pid_data_set(&g_pid_data, 1000, 25000, 10000);

            if (power.fault == MID_DP_FAULT_NO_ERROR)
            {
                power.state = MID_DP_STA_START;
            }
            printf("I\r\n");
        break;
        case MID_DP_STA_START:  //缓启动、使能常开的MOS、启动用于产生开关的MOS
            mid_digital_bootstrap_cap_charge_start();
            mid_digital_switch_mosfet_start();
            power.state = MID_DP_STA_RUN;
        break;    
        case MID_DP_STA_RUN:    //正常运行时在此处进行ADC采样值处理或者保护
            mid_digital_get_left_voltage(&power.left_voltage);
            mid_digital_get_right_voltage(&power.right_voltage);
            mid_digital_get_left_current(&power.left_current);
            mid_digital_get_right_current(&power.right_current);

            if (power.left_voltage > MID_DP_OVER_VOLTAGE_VALUE)
            {
                power.fault |= MID_DP_FAULT_OUT_OVER_VOLT;
                power.state = MID_DP_STA_ERROR;
            }
            else if (power.right_voltage > MID_DP_OVER_VOLTAGE_VALUE)
            {
                power.fault |= MID_DP_FAULT_OUT_OVER_VOLT;
                power.state = MID_DP_STA_ERROR;
            }
            else if (power.left_voltage < MID_DP_UNDER_VOLTAGE_VALUE)
            {
                power.fault |= MID_DP_FAULT_INPUT_UNDER_VOLTAGE;
                power.state = MID_DP_STA_ERROR;
            }            
            else
            {
                power.state = MID_DP_STA_COMMUNICATION;
            }
        break;   
        case MID_DP_STA_COMMUNICATION:  //与外部进行通信，报告数据和接收数据 
            commu_data.current_current = power.right_current;
            commu_data.current_voltage = power.right_voltage;
            mid_communication_send(&commu_data);
            mid_communication_receive(&commu_data);
            power.target_voltage = commu_data.target_voltage;
            power.target_current = commu_data.target_current;
            
            if (power.target_voltage + 2000 > power.left_voltage)
            {
                power.target_voltage = power.left_voltage-2000;
            }

            count++;

            if (count>5000)
            {
                alg_pid_data_set(&g_pid_data, 1000, 25000, power.target_voltage);
            }

            power.state = MID_DP_STA_RUN;
        break;         
        case MID_DP_STA_STOP:
            ;
        break;     
        case MID_DP_STA_ERROR:  //出错时先关闭，然后跳转到此处输出错误信息
            mid_digital_bootstrap_cap_charge_stop();
            mid_digital_switch_mosfet_stop();        
            printf("Power error\r\n");
            while(1);
        break;            
    }
}
