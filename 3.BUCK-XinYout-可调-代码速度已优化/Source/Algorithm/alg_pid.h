#ifndef __ALG_PID_H__
#define __ALG_PID_H__

#include <stdint.h>

#define MIN(a,b) ((a)<(b) ? (a) : (b))
#define MAX(a,b) ((a)>(b) ? (a) : (b))

typedef struct
{
    float   m_Ref;      //目标值
    float   m_Fdbk;     //反馈值
    float   m_E[4];     //误差
    float   m_U[4];
    float   m_K;
    float   m_Out;      //输出值
    float   m_Min;      //限制幅度
    float   m_Max;      //限制幅度

} alg_pid_data_t;

typedef struct
{
    float pid_Kp;               /* Proportional term scaling */
    float pid_Ki;               /* Integral term scaling */
    float pid_Kd;               /* Differential term scaling */
    float pid_Ks;               /* Anti windup scaling */
}alg_pid_param_t;

void alg_pid_control(alg_pid_data_t* p_data);
void alg_pid_data_set(alg_pid_data_t *p_data, float min, float max, float ref);
void alg_pid_parameter_set(alg_pid_param_t *p_pid);

#define CCMSRAM  __attribute__((section("ccmsram")))
//#define CCMSRAM
#endif // !__ALG_PID_H

