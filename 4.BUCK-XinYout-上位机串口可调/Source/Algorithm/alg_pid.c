#include "alg_pid.h"
#include <stdio.h>

alg_pid_param_t pid;

CCMSRAM float pid_int_term = 0;          /* Integral term */
CCMSRAM float prev_pid_antiw_term = 0;   /* Anti windup term */
CCMSRAM float err;                       /* Reference - feedback error */
CCMSRAM float d_err;                     /* Error derivative */
CCMSRAM float pid_output;                /* Output from PID computation  */
CCMSRAM float pid_output_sat;            /* Output with saturation applied */
CCMSRAM float pid_const_term = 0;        /* Constant term */


CCMSRAM void alg_pid_control(alg_pid_data_t* p_data)
{
    // Update error vector
    p_data->m_E[1] = p_data->m_E[0];
    p_data->m_E[0] = (p_data->m_Ref - p_data->m_Fdbk);
    err = p_data->m_E[0];
    d_err = (p_data->m_E[0] - p_data->m_E[1]);

    // Integrate error with anti-windup
    pid_int_term += (pid.pid_Ki * (err - prev_pid_antiw_term));

    // PID computation
    pid_output = (pid_const_term + (pid.pid_Kp * err) + (pid.pid_Kd * d_err) + pid_int_term);

    // Actuator Saturation
    pid_output_sat = MIN( pid_output , p_data->m_Max );
    //pid_output_sat = MAX( pid_output , -p_data->m_Max );

    if (pid_output_sat < p_data->m_Min)
	{
      pid_output_sat = p_data->m_Min;
	}

    //Compute anti-windup for next PID execution
    prev_pid_antiw_term = ((pid_output - pid_output_sat) * pid.pid_Ks);

    // Return value
    p_data->m_Out = (int32_t)pid_output_sat;
}

void alg_pid_parameter_set(alg_pid_param_t *p_pid)
{
    pid.pid_Kp = p_pid->pid_Kp;
    pid.pid_Ki = p_pid->pid_Ki;
    pid.pid_Kd = p_pid->pid_Kd;
    pid.pid_Ks = p_pid->pid_Ks;
}

void alg_pid_parameter_get(alg_pid_param_t *p_pid)
{
    p_pid->pid_Kp = pid.pid_Kp;
    p_pid->pid_Ki = pid.pid_Ki;
    p_pid->pid_Kd = pid.pid_Kd;
    p_pid->pid_Ks = pid.pid_Ks;
}

/**
 * @brief 设置PID数据中的目标值、最大输出值、最小输出值
 * 
 * @param p_data 
 * @param min 最大输出值
 * @param max 最小输出值
 * @param ref 目标值
 */
void alg_pid_data_set(alg_pid_data_t *p_data, float min, float max, float ref)
{
    p_data->m_Fdbk = 0;
    p_data->m_E[0] = 0;
    p_data->m_E[1] = 0;
    p_data->m_E[2] = 0;
    p_data->m_E[3] = 0;
    p_data->m_U[0] = 0;
    p_data->m_U[1] = 0;
    p_data->m_U[2] = 0;
    p_data->m_U[3] = 0;
    p_data->m_K = 0;
    p_data->m_Out = 0;

    p_data->m_Min = min;
    p_data->m_Max = max;
    p_data->m_Ref = ref;
}

