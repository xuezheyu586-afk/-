/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)


#define GPIO_HFXT_PORT                                                     GPIOA
#define GPIO_HFXIN_PIN                                             DL_GPIO_PIN_5
#define GPIO_HFXIN_IOMUX                                         (IOMUX_PINCM10)
#define GPIO_HFXOUT_PIN                                            DL_GPIO_PIN_6
#define GPIO_HFXOUT_IOMUX                                        (IOMUX_PINCM11)
#define CPUCLK_FREQ                                                     80000000



/* Defines for PWM_MOTOR_L */
#define PWM_MOTOR_L_INST                                                   TIMA1
#define PWM_MOTOR_L_INST_IRQHandler                             TIMA1_IRQHandler
#define PWM_MOTOR_L_INST_INT_IRQN                               (TIMA1_INT_IRQn)
#define PWM_MOTOR_L_INST_CLK_FREQ                                       80000000
/* GPIO defines for channel 1 */
#define GPIO_PWM_MOTOR_L_C1_PORT                                           GPIOA
#define GPIO_PWM_MOTOR_L_C1_PIN                                   DL_GPIO_PIN_16
#define GPIO_PWM_MOTOR_L_C1_IOMUX                                (IOMUX_PINCM38)
#define GPIO_PWM_MOTOR_L_C1_IOMUX_FUNC               IOMUX_PINCM38_PF_TIMA1_CCP1
#define GPIO_PWM_MOTOR_L_C1_IDX                              DL_TIMER_CC_1_INDEX

/* Defines for PWM_MOTOR_R */
#define PWM_MOTOR_R_INST                                                   TIMA0
#define PWM_MOTOR_R_INST_IRQHandler                             TIMA0_IRQHandler
#define PWM_MOTOR_R_INST_INT_IRQN                               (TIMA0_INT_IRQn)
#define PWM_MOTOR_R_INST_CLK_FREQ                                       80000000
/* GPIO defines for channel 0 */
#define GPIO_PWM_MOTOR_R_C0_PORT                                           GPIOA
#define GPIO_PWM_MOTOR_R_C0_PIN                                    DL_GPIO_PIN_8
#define GPIO_PWM_MOTOR_R_C0_IOMUX                                (IOMUX_PINCM19)
#define GPIO_PWM_MOTOR_R_C0_IOMUX_FUNC               IOMUX_PINCM19_PF_TIMA0_CCP0
#define GPIO_PWM_MOTOR_R_C0_IDX                              DL_TIMER_CC_0_INDEX



/* Defines for TIMER_TICK */
#define TIMER_TICK_INST                                                  (TIMG6)
#define TIMER_TICK_INST_IRQHandler                              TIMG6_IRQHandler
#define TIMER_TICK_INST_INT_IRQN                                (TIMG6_INT_IRQn)
#define TIMER_TICK_INST_LOAD_VALUE                                      (19999U)
/* Defines for TIMER_MPU6050 */
#define TIMER_MPU6050_INST                                               (TIMG0)
#define TIMER_MPU6050_INST_IRQHandler                           TIMG0_IRQHandler
#define TIMER_MPU6050_INST_INT_IRQN                             (TIMG0_INT_IRQn)
#define TIMER_MPU6050_INST_LOAD_VALUE                                    (9999U)




/* Defines for I2C_MPU6050 */
#define I2C_MPU6050_INST                                                    I2C0
#define I2C_MPU6050_INST_IRQHandler                              I2C0_IRQHandler
#define I2C_MPU6050_INST_INT_IRQN                                  I2C0_INT_IRQn
#define I2C_MPU6050_BUS_SPEED_HZ                                          400000
#define GPIO_I2C_MPU6050_SDA_PORT                                          GPIOA
#define GPIO_I2C_MPU6050_SDA_PIN                                   DL_GPIO_PIN_0
#define GPIO_I2C_MPU6050_IOMUX_SDA                                (IOMUX_PINCM1)
#define GPIO_I2C_MPU6050_IOMUX_SDA_FUNC                 IOMUX_PINCM1_PF_I2C0_SDA
#define GPIO_I2C_MPU6050_SCL_PORT                                          GPIOA
#define GPIO_I2C_MPU6050_SCL_PIN                                   DL_GPIO_PIN_1
#define GPIO_I2C_MPU6050_IOMUX_SCL                                (IOMUX_PINCM2)
#define GPIO_I2C_MPU6050_IOMUX_SCL_FUNC                 IOMUX_PINCM2_PF_I2C0_SCL


/* Defines for DebugUart */
#define DebugUart_INST                                                     UART0
#define DebugUart_INST_FREQUENCY                                         4000000
#define DebugUart_INST_IRQHandler                               UART0_IRQHandler
#define DebugUart_INST_INT_IRQN                                   UART0_INT_IRQn
#define GPIO_DebugUart_RX_PORT                                             GPIOA
#define GPIO_DebugUart_TX_PORT                                             GPIOA
#define GPIO_DebugUart_RX_PIN                                     DL_GPIO_PIN_11
#define GPIO_DebugUart_TX_PIN                                     DL_GPIO_PIN_10
#define GPIO_DebugUart_IOMUX_RX                                  (IOMUX_PINCM22)
#define GPIO_DebugUart_IOMUX_TX                                  (IOMUX_PINCM21)
#define GPIO_DebugUart_IOMUX_RX_FUNC                   IOMUX_PINCM22_PF_UART0_RX
#define GPIO_DebugUart_IOMUX_TX_FUNC                   IOMUX_PINCM21_PF_UART0_TX
#define DebugUart_BAUD_RATE                                             (115200)
#define DebugUart_IBRD_4_MHZ_115200_BAUD                                     (2)
#define DebugUart_FBRD_4_MHZ_115200_BAUD                                    (11)





/* Defines for ADC12_0 */
#define ADC12_0_INST                                                        ADC0
#define ADC12_0_INST_IRQHandler                                  ADC0_IRQHandler
#define ADC12_0_INST_INT_IRQN                                    (ADC0_INT_IRQn)
#define ADC12_0_ADCMEM_ADC_CH0                                DL_ADC12_MEM_IDX_0
#define ADC12_0_ADCMEM_ADC_CH0_REF               DL_ADC12_REFERENCE_VOLTAGE_VDDA
#define ADC12_0_ADCMEM_ADC_CH0_REF_VOLTAGE_V                                     3.3
#define GPIO_ADC12_0_C0_PORT                                               GPIOA
#define GPIO_ADC12_0_C0_PIN                                       DL_GPIO_PIN_27



/* Port definition for Pin Group LED1 */
#define LED1_PORT                                                        (GPIOB)

/* Defines for PIN_22: GPIOB.22 with pinCMx 50 on package pin 21 */
#define LED1_PIN_22_PIN                                         (DL_GPIO_PIN_22)
#define LED1_PIN_22_IOMUX                                        (IOMUX_PINCM50)
/* Port definition for Pin Group GPIO_MPU6050 */
#define GPIO_MPU6050_PORT                                                (GPIOA)

/* Defines for PIN_MPU6050_INT: GPIOA.28 with pinCMx 3 on package pin 35 */
// pins affected by this interrupt request:["PIN_MPU6050_INT"]
#define GPIO_MPU6050_INT_IRQN                                   (GPIOA_INT_IRQn)
#define GPIO_MPU6050_INT_IIDX                   (DL_INTERRUPT_GROUP1_IIDX_GPIOA)
#define GPIO_MPU6050_PIN_MPU6050_INT_IIDX                   (DL_GPIO_IIDX_DIO28)
#define GPIO_MPU6050_PIN_MPU6050_INT_PIN                        (DL_GPIO_PIN_28)
#define GPIO_MPU6050_PIN_MPU6050_INT_IOMUX                        (IOMUX_PINCM3)
/* Port definition for Pin Group GPIO_ENCODER */
#define GPIO_ENCODER_PORT                                                (GPIOB)

/* Defines for PIN_LA: GPIOB.0 with pinCMx 12 on package pin 47 */
// pins affected by this interrupt request:["PIN_LA","PIN_LB","PIN_RA","PIN_RB"]
#define GPIO_ENCODER_INT_IRQN                                   (GPIOB_INT_IRQn)
#define GPIO_ENCODER_INT_IIDX                   (DL_INTERRUPT_GROUP1_IIDX_GPIOB)
#define GPIO_ENCODER_PIN_LA_IIDX                             (DL_GPIO_IIDX_DIO0)
#define GPIO_ENCODER_PIN_LA_PIN                                  (DL_GPIO_PIN_0)
#define GPIO_ENCODER_PIN_LA_IOMUX                                (IOMUX_PINCM12)
/* Defines for PIN_LB: GPIOB.1 with pinCMx 13 on package pin 48 */
#define GPIO_ENCODER_PIN_LB_IIDX                             (DL_GPIO_IIDX_DIO1)
#define GPIO_ENCODER_PIN_LB_PIN                                  (DL_GPIO_PIN_1)
#define GPIO_ENCODER_PIN_LB_IOMUX                                (IOMUX_PINCM13)
/* Defines for PIN_RA: GPIOB.2 with pinCMx 15 on package pin 50 */
#define GPIO_ENCODER_PIN_RA_IIDX                             (DL_GPIO_IIDX_DIO2)
#define GPIO_ENCODER_PIN_RA_PIN                                  (DL_GPIO_PIN_2)
#define GPIO_ENCODER_PIN_RA_IOMUX                                (IOMUX_PINCM15)
/* Defines for PIN_RB: GPIOB.3 with pinCMx 16 on package pin 51 */
#define GPIO_ENCODER_PIN_RB_IIDX                             (DL_GPIO_IIDX_DIO3)
#define GPIO_ENCODER_PIN_RB_PIN                                  (DL_GPIO_PIN_3)
#define GPIO_ENCODER_PIN_RB_IOMUX                                (IOMUX_PINCM16)
/* Port definition for Pin Group GPIO_MOTOR_L */
#define GPIO_MOTOR_L_PORT                                                (GPIOB)

/* Defines for GPIO_MOTOR_L_IN1: GPIOB.18 with pinCMx 44 on package pin 15 */
#define GPIO_MOTOR_L_GPIO_MOTOR_L_IN1_PIN                       (DL_GPIO_PIN_18)
#define GPIO_MOTOR_L_GPIO_MOTOR_L_IN1_IOMUX                      (IOMUX_PINCM44)
/* Defines for GPIO_MOTOR_L_IN2: GPIOB.17 with pinCMx 43 on package pin 14 */
#define GPIO_MOTOR_L_GPIO_MOTOR_L_IN2_PIN                       (DL_GPIO_PIN_17)
#define GPIO_MOTOR_L_GPIO_MOTOR_L_IN2_IOMUX                      (IOMUX_PINCM43)
/* Port definition for Pin Group GPIO_MOTOR_R */
#define GPIO_MOTOR_R_PORT                                                (GPIOB)

/* Defines for GPIO_MOTOR_R_IN1: GPIOB.24 with pinCMx 52 on package pin 23 */
#define GPIO_MOTOR_R_GPIO_MOTOR_R_IN1_PIN                       (DL_GPIO_PIN_24)
#define GPIO_MOTOR_R_GPIO_MOTOR_R_IN1_IOMUX                      (IOMUX_PINCM52)
/* Defines for GPIO_MOTOR_R_IN2: GPIOB.25 with pinCMx 56 on package pin 27 */
#define GPIO_MOTOR_R_GPIO_MOTOR_R_IN2_PIN                       (DL_GPIO_PIN_25)
#define GPIO_MOTOR_R_GPIO_MOTOR_R_IN2_IOMUX                      (IOMUX_PINCM56)
/* Port definition for Pin Group Gray_Address */
#define Gray_Address_PORT                                                (GPIOA)

/* Defines for P0: GPIOA.14 with pinCMx 36 on package pin 7 */
#define Gray_Address_P0_PIN                                     (DL_GPIO_PIN_14)
#define Gray_Address_P0_IOMUX                                    (IOMUX_PINCM36)
/* Defines for P1: GPIOA.13 with pinCMx 35 on package pin 6 */
#define Gray_Address_P1_PIN                                     (DL_GPIO_PIN_13)
#define Gray_Address_P1_IOMUX                                    (IOMUX_PINCM35)
/* Defines for P2: GPIOA.12 with pinCMx 34 on package pin 5 */
#define Gray_Address_P2_PIN                                     (DL_GPIO_PIN_12)
#define Gray_Address_P2_IOMUX                                    (IOMUX_PINCM34)



/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_PWM_MOTOR_L_init(void);
void SYSCFG_DL_PWM_MOTOR_R_init(void);
void SYSCFG_DL_TIMER_TICK_init(void);
void SYSCFG_DL_TIMER_MPU6050_init(void);
void SYSCFG_DL_I2C_MPU6050_init(void);
void SYSCFG_DL_DebugUart_init(void);
void SYSCFG_DL_ADC12_0_init(void);

void SYSCFG_DL_SYSTICK_init(void);

bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
