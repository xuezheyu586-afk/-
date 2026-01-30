#include "Motor.h"
#include "stdio.h"
#include "mpu6050.h"

CAR SMartCar =
{
    .LeftWheelSpeed = 0.0f,
    .TargetLeftSpeed = 0.0f,
    .RightWheelSpeed = 0.0f,
    .TargetRightSpeed = 0.0f,
    .CarXSpeed = 0.0f,
    .CarZSpeed = 0.0f,
    .CarAngel = 0.0f
};
ENCODER_RES MotorLeftEncoder;
ENCODER_RES MotorRightEncoder;
PidTypeDef LeftMotorPid;
PidTypeDef RightMotorPid;



float LeftMotorPidNum[3] = {200, 0, 0};
float RightMotorPidNum[3] = {260,0,0};

void PID_Calc_to_PWM(void)
{
    PID_Calc(&LeftMotorPid, SMartCar.LeftWheelSpeed, SMartCar.TargetLeftSpeed);
    pidToPwm(&LeftMotorPid, PWM_MOTOR_L_INST, GPIO_PWM_MOTOR_L_C1_IDX, GPIO_MOTOR_L_PORT, GPIO_MOTOR_L_GPIO_MOTOR_L_IN1_PIN, GPIO_MOTOR_L_PORT, GPIO_MOTOR_L_GPIO_MOTOR_L_IN2_PIN);

    PID_Calc(&RightMotorPid, SMartCar.RightWheelSpeed, SMartCar.TargetRightSpeed);
    pidToPwm(&RightMotorPid, PWM_MOTOR_R_INST, GPIO_PWM_MOTOR_R_C0_IDX, GPIO_MOTOR_R_PORT, GPIO_MOTOR_R_GPIO_MOTOR_R_IN1_PIN, GPIO_MOTOR_R_PORT, GPIO_MOTOR_R_GPIO_MOTOR_R_IN2_PIN);
    //	printf("PID out:%f\r\n",leftMotorPid.out);
}

//电机参数和编码器初始化
void EncoderInit(void)
{
    NVIC_ClearPendingIRQ(GPIOB_INT_IRQn);
    NVIC_EnableIRQ(GPIOB_INT_IRQn);
    PID_Init(&LeftMotorPid, PID_POSITION, LeftMotorPidNum, 9999, 2000);
    PID_Init(&RightMotorPid, PID_POSITION, RightMotorPidNum, 9999, 2000);
}


//编码器数据更新，根据定时器间隔进行更新
void EncoderUpdate(void)
{
    MotorLeftEncoder.count = MotorLeftEncoder.temp_count;
    SMartCar.LeftWheelSpeed = (float)MotorLeftEncoder.count / 26 / 0.02 * 60 / 48;
    MotorLeftEncoder.dir = (MotorLeftEncoder.count >= 0) ? FORWARD : REVERSAL;
    MotorLeftEncoder.temp_count = 0;

    MotorRightEncoder.count = MotorRightEncoder.temp_count;
    SMartCar.RightWheelSpeed = (float)MotorRightEncoder.count / 26 / 0.02 * 60 / 48;
    MotorRightEncoder.dir = (MotorRightEncoder.count >= 0) ? FORWARD : REVERSAL;

    MotorRightEncoder.temp_count = 0;
    SMartCar.TargetLeftSpeed = (SMartCar.CarXSpeed + (WHEEL_BASE / 2.0) * SMartCar.CarZSpeed) * 293.8f;
    SMartCar.TargetRightSpeed = -(SMartCar.CarXSpeed - (WHEEL_BASE / 2.0) * SMartCar.CarZSpeed) * 293.8f;
}

//外部中断处理函数
void GROUP1_IRQHandler(void)
{
    uint32_t GpioState,GpioAState;
    GpioState = DL_GPIO_getEnabledInterruptStatus(GPIO_ENCODER_PORT, GPIO_ENCODER_PIN_LA_PIN | GPIO_ENCODER_PIN_LB_PIN | GPIO_ENCODER_PIN_RA_PIN | GPIO_ENCODER_PIN_RB_PIN );
	GpioAState = DL_GPIO_getEnabledInterruptStatus(GPIO_MPU6050_PORT,GPIO_MPU6050_PIN_MPU6050_INT_PIN);
    if((GpioState & GPIO_ENCODER_PIN_LA_PIN) == GPIO_ENCODER_PIN_LA_PIN)
    {
        //如果在A相上升沿下，B相为低电平
        if(!DL_GPIO_readPins(GPIO_ENCODER_PORT, GPIO_ENCODER_PIN_LB_PIN))
        {
            MotorLeftEncoder.temp_count--;
        }
        else
        {
            MotorLeftEncoder.temp_count++;
        }
        DL_GPIO_clearInterruptStatus(GPIO_ENCODER_PORT, GPIO_ENCODER_PIN_LA_PIN);
    }
    else if((GpioState & GPIO_ENCODER_PIN_LB_PIN) == GPIO_ENCODER_PIN_LB_PIN)
    {
        //如果在B相上升沿下，A相为低电平
        if(!DL_GPIO_readPins(GPIO_ENCODER_PORT, GPIO_ENCODER_PIN_LA_PIN))
        {
            MotorLeftEncoder.temp_count++;
        }
        else
        {
            MotorLeftEncoder.temp_count--;
        }
        DL_GPIO_clearInterruptStatus(GPIO_ENCODER_PORT, GPIO_ENCODER_PIN_LB_PIN);
    }
    else if((GpioState & GPIO_ENCODER_PIN_RA_PIN) == GPIO_ENCODER_PIN_RA_PIN)
    {
        //如果在A相上升沿下，B相为低电平
        if(!DL_GPIO_readPins(GPIO_ENCODER_PORT, GPIO_ENCODER_PIN_RB_PIN))
        {
            MotorRightEncoder.temp_count--;
        }
        else
        {
            MotorRightEncoder.temp_count++;
        }
        DL_GPIO_clearInterruptStatus(GPIO_ENCODER_PORT, GPIO_ENCODER_PIN_RA_PIN);
    }
    else if((GpioState & GPIO_ENCODER_PIN_RB_PIN) == GPIO_ENCODER_PIN_RB_PIN)
    {
        //如果在B相上升沿下，A相为低电平
        if(!DL_GPIO_readPins(GPIO_ENCODER_PORT, GPIO_ENCODER_PIN_RA_PIN))
        {
            MotorRightEncoder.temp_count++;
        }
        else
        {
            MotorRightEncoder.temp_count--;
        }
        DL_GPIO_clearInterruptStatus(GPIO_ENCODER_PORT, GPIO_ENCODER_PIN_RB_PIN);
    }
	else if((GpioAState & GPIO_MPU6050_PIN_MPU6050_INT_PIN)==GPIO_MPU6050_PIN_MPU6050_INT_PIN)
	{
		Read_Quad();
		DL_GPIO_clearInterruptStatus(GPIO_MPU6050_PORT, GPIO_MPU6050_PIN_MPU6050_INT_PIN);
	}
}


