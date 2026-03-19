#ifndef __MID_DIGITAL_POWER_H__
#define __MID_DIGITAL_POWER_H__

#include <stdint.h>

#define MID_DP_OVER_VOLTAGE_VALUE               (48000)  //过压值(mV)
#define MID_DP_UNDER_VOLTAGE_VALUE              (12000)  //欠压值(mV)
#define MID_DP_OVER_CURRENT_VALUE               (5000)  //过流值(mA)

#define  MID_DP_FAULT_NO_ERROR                  (uint16_t)(0x0000u)
#define  MID_DP_FAULT_START_UP_OK               (uint16_t)(0x0001u) //0001
#define  MID_DP_FAULT_OUT_OVER_VOLT             (uint16_t)(0x0002u) //0010
#define  MID_DP_FAULT_SHORT_CIRCUIT             (uint16_t)(0x0004u) //0100
#define  MID_DP_FAULT_OVER_CURRENT              (uint16_t)(0x0008u)
#define  MID_DP_FAULT_OVER_TEMP                 (uint16_t)(0x0010u)
#define  MID_DP_FAULT_INPUT_UNDER_VOLTAGE       (uint16_t)(0x0020u)
#define  MID_DP_FAULT_RECEIVED_ERROR            (uint16_t)(0x0040u)
#define  MID_DP_FAULT_COMMUNICATION_ERR         (uint16_t)(0xE000u)

typedef enum
{
    MID_DP_TP_BUCK = 0,    
    MID_DP_TP_BOOST, 
    MID_DP_TP_BUCK_BOOST,          //该选项需要双向电源才能支持
} mid_dp_topology_t;

typedef enum 
{
    MID_DP_MD_PWM = 0,
    //MID_DP_MD_PFM,
    //MID_DP_MD_PSM,
} mid_dp_modulation_t;

typedef enum 
{
    MID_DP_CM_VOLTAGE = 0,               
    MID_DP_CM_AVERAGE_CURRENT, 
    //MID_DP_CM_PEAK_CURRENT         
} mid_dp_control_mode_t;

typedef enum 
{
    MID_DP_STA_IDLE = 0,      /**< Persistent state, following state can be INIT if all required input conditions are satisfied or STOP if there is a fault condition */
    MID_DP_STA_INIT,      /**< "Pass-through" state, the code to be executed only once between IDLE and START states its intended to be here executed. Following state is normally START but it can also be STOP if there is a fault condition */
    MID_DP_STA_START,     /**< Persistent state where the DCDC start-up is intended to be executed (ramp-up Vbus). The following state is normally RUN as soon the bus reference voltage is reached. Another possible following state is STOP if there is a fault condition */
    MID_DP_STA_RUN,       /**< Persistent state with DCDC running. The following state is STOP if there is a fault condition */
    MID_DP_STA_STOP,      /**< "Pass-through" state where PWM are disabled. The state machine can be moved from any condition directly to this state by DCDC_FaultProcessing method. following state is ERROR */
    MID_DP_STA_ERROR,     /**< Persistent state with DCDC stopped. The following state is WAIT until all expected trials are over. Then, depending on error condition, the next state is either FAULT or either IDLE */
    MID_DP_STA_FAULT,     /**< Persistent state after a fault */
    MID_DP_STA_WAIT,       /**< "Pass-through" state where the application is intended to go after the fault conditions disappeared for a defined wait time. Following state is normally ERROR */
    MID_DP_STA_COMMUNICATION, /**< Persistent state  */
} mid_dp_state_t;

typedef enum 
{
    MID_DP_DIR_X_IN_Y_OUT = 0,
    MID_DP_DIR_X_OUT_Y_IN,
}mid_dp_direction_t;

typedef struct
{
    mid_dp_topology_t topology;
    mid_dp_modulation_t modulation;
    mid_dp_control_mode_t control_mode;
    mid_dp_state_t state;
    mid_dp_direction_t direction;
    uint16_t fault;
    uint16_t left_voltage;
    uint16_t right_voltage;
    int16_t left_current;
    int16_t right_current;
    uint16_t target_voltage;
    uint16_t target_current;
}mid_dp_power_t;

void mid_digital_init(void);
void mid_digital_power_process(void);


#endif // !__MID_DIGITAPOWH_H__

