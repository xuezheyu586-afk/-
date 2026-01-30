#ifndef PID_H
#define PID_H

#include <stdint.h>
#include <stddef.h>
#include "ti_msp_dl_config.h"

typedef struct
{
    uint8_t mode;
    // PID 三参数
    float Kp;
    float Ki;
    float Kd;

    float max_out;  // 最大输出
    float max_iout; // 最大积分输出

    float set;
    float fdb;

    float out;
    float Pout;
    float Iout;
    float Dout;
    float Dbuf[3];  // 微分项 0最新 1上一次 2上上次
    float error[3]; // 误差项 0最新 1上一次 2上上次
} PidTypeDef;

enum PID_MODE
{
    PID_POSITION = 0,
    PID_DELTA
};

#define LimitMax(input, max)   \
    {                          \
        if (input > max)       \
        {                      \
            input = max;       \
        }                      \
        else if (input < -max) \
        {                      \
            input = -max;      \
        }                      \
    }

// 函数声明
void PID_Init(PidTypeDef *pid, uint8_t mode, const float PID[3], float max_out, float max_iout);
float PID_Calc(PidTypeDef *pid, float ref, float set);
void PID_clear(PidTypeDef *pid);
void pid_reset(PidTypeDef *pid, float p, float i, float d);
void pidToPwm(PidTypeDef *pid,
              GPTIMER_Regs *htim, DL_TIMER_CC_INDEX channel,
              GPIO_Regs *GPIO_DIR1, int GPIO_Pin1,
              GPIO_Regs *GPIO_DIR2, int GPIO_Pin2);
#endif // PID_H