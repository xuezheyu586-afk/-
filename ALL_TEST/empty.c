#include "ti_msp_dl_config.h"
#include "DebugUART.h"
#include "stdio.h"
#include "Motor.h"
#include "Timer.h"
#include "SysTime.h"
#include "mpu6050.h"
#include "Delay.h"
#include "Adc.h"
#include "No_Mcu_Ganv_Grayscale_Sensor.h"
#include "Pid.h"


PidTypeDef FindLinePid;
PidTypeDef TurnPid;
float FindLinePidNum[3] = {0.0005, 0, 0};
float TurnPidNum[3] = {0.1, 0, 2};


extern CAR SMartCar;
unsigned short white[8] = {800, 1500, 950, 650, 1000, 1200, 1000, 1900}; // 存储白色校准值的数组
unsigned short black[8] = {130, 300, 250, 100, 250, 200, 200, 500}; // 存储黑色校准值的数组
No_MCU_Sensor sensor_ganv;              // 传感器数据结构体


unsigned char Digtal;							 // 数字量

int count_ones(unsigned char byte)
{
    int count = 0;
    while(byte)
    {
        count += byte & 1;
        byte >>= 1;
    }
    return count;
}




int result_angle;
float now_angle;
int find_line_num;

int main(void)
{
    SYSCFG_DL_init();
    SysTick_Init();
	  DebugUartInit();
    delay_ms(1000);
  //MPU6050_Init();
  //delay_ms(8000);
		No_MCU_Ganv_Sensor_Init(&sensor_ganv, white, black);
		NVIC_EnableIRQ(ADC12_0_INST_INT_IRQN);
    EncoderInit();
    TimerInit();

    PID_Init(&FindLinePid, PID_POSITION, FindLinePidNum, 10, 2);
		PID_Init(&TurnPid, PID_POSITION, TurnPidNum, 10, 5);
while(1)
    {
      //printf("Systern Runing!");
        No_Mcu_Ganv_Sensor_Task_Without_tick(&sensor_ganv);
        result_angle = CalculateNormalizedValue(sensor_ganv.Normal_value, 1);
        find_line_num = count_ones(sensor_ganv.Digtal);
      //SMartCar.CarZSpeed = -PID_Calc(&FindLinePid, result_angle, SMartCar.CarAngel);

  		// 用灰度偏差做转向闭环：目标=0，反馈=result_angle
				SMartCar.CarZSpeed = PID_Calc(&FindLinePid, result_angle, 0.0f);
			
//        if(count_ones(sensor_ganv.Digtal) == 8)
//        {
//            float target = now_angle;   // e.g., 0.0f
//            float current = yaw;                // e.g., -179.0f

//            float current_equiv = current;
//            if(current_equiv - target > 180.0f)  current_equiv -= 360.0f;
//            if(current_equiv - target < -180.0f) current_equiv += 360.0f;
//            SMartCar.CarZSpeed = PID_Calc(&TurnPid, target, current_equiv);
//            if(fabs(TurnPid.set - TurnPid.fdb) < 3.0)
//            {
//                SMartCar.CarXSpeed = 0.4 ;
//            }
//            else
//            {
//                SMartCar.CarXSpeed = 0.2 ;
//            }
//        }
//        else
//        {
//            SMartCar.CarXSpeed = 0.3;
//            now_angle = yaw+20;
//        }


// 现在可以直接用 standard PID: error = target - current_equiv
//       SMartCar.CarZSpeed = PID_Calc(&TurnPid, target, current_equiv);
    }
}
