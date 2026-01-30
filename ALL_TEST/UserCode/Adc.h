#ifndef __ADC_H
#define __ADC_H

#include "ti_msp_dl_config.h"
#include <stdint.h>

unsigned int adc_getValue(void);//读取ADC的数据
void AdcInit(void);

#endif