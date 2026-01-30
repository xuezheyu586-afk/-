#include "Timer.h"
#include "Motor.h"
#include "stdio.h"
#include "Pid.h"

void TimerInit(void)
{
    //定时器中断
    NVIC_ClearPendingIRQ(TIMER_TICK_INST_INT_IRQN);
    NVIC_EnableIRQ(TIMER_TICK_INST_INT_IRQN);
	  NVIC_ClearPendingIRQ(TIMER_MPU6050_INST_INT_IRQN);
    NVIC_EnableIRQ(TIMER_MPU6050_INST_INT_IRQN);
}
void TIMER_TICK_INST_IRQHandler(void)
{
    //20ms归零中断触发
    if(DL_TimerA_getPendingInterrupt(TIMER_TICK_INST) == DL_TIMER_IIDX_ZERO)
    {
			SMartCar.CarXSpeed = 0.3f;
    //编码器更新
      EncoderUpdate();
		//PID计算
      PID_Calc_to_PWM();
    }
	
}

void TIMER_MPU6050_INST_IRQHandler(void)
{	
	
	if(DL_TimerA_getPendingInterrupt(TIMER_MPU6050_INST)==DL_TIMER_IIDX_ZERO)
	{
		
		
	}
}