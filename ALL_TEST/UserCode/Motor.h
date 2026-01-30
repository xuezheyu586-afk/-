#ifndef __ENCODER_H
#define __ENCODER_H

#include "ti_msp_dl_config.h"
#include "Pid.h"


//小车轮距
#define WHEEL_BASE 0.16

typedef enum {
    FORWARD,  // 正向
    REVERSAL  // 反向
} ENCODER_DIR;

typedef struct {
    volatile long long temp_count; //保存实时计数值
    int count;         						 //根据定时器时间更新的计数值
    ENCODER_DIR dir;            	 //旋转方向
} ENCODER_RES;


typedef struct{
	float LeftWheelSpeed;
	float TargetLeftSpeed;
	float RightWheelSpeed;
	float TargetRightSpeed;
	float CarXSpeed;
	float CarZSpeed;
	float CarAngel;
}CAR;

extern CAR SMartCar;
void EncoderInit(void);
void EncoderUpdate(void);
void PID_Calc_to_PWM(void);
void Mpu6050Update(void);
#endif