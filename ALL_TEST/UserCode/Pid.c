#include "Pid.h"
#include "stdio.h"
#include <stdlib.h>
void PID_Init(PidTypeDef *pid, uint8_t mode, const float PID[3], float max_out, float max_iout)
{
    if(pid == NULL || PID == NULL) return;
 
    pid->mode = mode;
    pid->Kp = PID[0];
    pid->Ki = PID[1];
    pid->Kd = PID[2];
    pid->max_out = max_out;
    pid->max_iout = max_iout;

    // 初始化所有缓冲区
    for(int i = 0; i < 3; i++)
    {
        pid->Dbuf[i] = 0.0f;
        pid->error[i] = 0.0f;
    }

    pid->Pout = 0.0f;
    pid->Iout = 0.0f;
    pid->Dout = 0.0f;
    pid->out = 0.0f;
    pid->fdb = 0.0f;
    pid->set = 0.0f;
}

float PID_Calc(PidTypeDef *pid, float ref, float set)
{
    if(pid == NULL) return 0.0f;

    // 前移历史数据
    pid->error[2] = pid->error[1];
    pid->error[1] = pid->error[0];
    pid->Dbuf[2] = pid->Dbuf[1];
    pid->Dbuf[1] = pid->Dbuf[0];

    // 更新当前数据
    pid->set = set;
    pid->fdb = ref;
    pid->error[0] = set - ref;

    // 位置式PID
    if(pid->mode == PID_POSITION)
    {
        pid->Pout = pid->Kp * pid->error[0];

        // 积分项更新
        pid->Iout += pid->Ki * pid->error[0];
        LimitMax(pid->Iout, pid->max_iout);

        // 微分项更新
        pid->Dbuf[0] = pid->error[0] - pid->error[1];
        pid->Dout = pid->Kd * pid->Dbuf[0];

        // 总输出
        pid->out = pid->Pout + pid->Iout + pid->Dout;
        LimitMax(pid->out, pid->max_out);
    }
    // 增量式PID
    else if(pid->mode == PID_DELTA)
    {
        pid->Pout = pid->Kp * (pid->error[0] - pid->error[1]);
        pid->Iout = pid->Ki * pid->error[0];

        // 二阶微分
        pid->Dbuf[0] = pid->error[0] - 2 * pid->error[1] + pid->error[2];
        pid->Dout = pid->Kd * pid->Dbuf[0];

        // 增量输出
        pid->out += pid->Pout + pid->Iout + pid->Dout;
        LimitMax(pid->out, pid->max_out);
    }

    return pid->out;
}

void PID_clear(PidTypeDef *pid)
{
    if(pid == NULL) return;

    for(int i = 0; i < 3; i++)
    {
        pid->Dbuf[i] = 0.0f;
        pid->error[i] = 0.0f;
    }

    pid->Pout = 0.0f;
    pid->Iout = 0.0f;
    pid->Dout = 0.0f;
    pid->out = 0.0f;
    pid->fdb = 0.0f;
    pid->set = 0.0f;
}

void pid_reset(PidTypeDef *pid, float p, float i, float d)
{
    if(pid == NULL) return;

    pid->Kp = p;
    pid->Ki = i;
    pid->Kd = d;

    // 保留限幅参数，只重置计算参数
    pid->Pout = 0.0f;
    pid->Iout = 0.0f;
    pid->Dout = 0.0f;
    pid->out = 0.0f;
}

#define PWM_MAX 9999

void pidToPwm(PidTypeDef *pid,
              GPTIMER_Regs *htim, DL_TIMER_CC_INDEX channel,
              GPIO_Regs *GPIO_DIR1, int GPIO_Pin1,
              GPIO_Regs *GPIO_DIR2, int GPIO_Pin2)
{
    int32_t output = pid->out;  // 假设 pid->out 是 int16_t 或 int32_t

    // 限幅处理（防止超出 PWM 范围）
    if(output > PWM_MAX)
    {
        output = PWM_MAX;
    }
    else if(output < -PWM_MAX)
    {
        output = -PWM_MAX;
    }

    uint32_t pwm_val = (uint32_t)abs(output);

    if(output < 0)
    {
        // 正转：DIR1 = HIGH, DIR2 = LOW
        DL_GPIO_setPins(GPIO_DIR1, GPIO_Pin1);
        DL_GPIO_clearPins(GPIO_DIR2, GPIO_Pin2);
    }
    else if(output > 0)
    {
        // 反转：DIR1 = LOW, DIR2 = HIGH
        DL_GPIO_setPins(GPIO_DIR2, GPIO_Pin2);
        DL_GPIO_clearPins(GPIO_DIR1, GPIO_Pin1);
    }
    else
    {
        // 停止：两个方向都拉低（或根据驱动芯片要求）
        DL_GPIO_clearPins(GPIO_DIR1, GPIO_Pin1);
        DL_GPIO_clearPins(GPIO_DIR2, GPIO_Pin2);
        pwm_val = 0;
    }

    DL_TimerG_setCaptureCompareValue(htim, pwm_val, channel);
}