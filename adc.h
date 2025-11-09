#if ! defined __ADC_H
#define __ADC_H
#include "lcd.h"
#include <stdlib.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/adc.h"
#include "lcd.h"
#include "stdio.h"


// adc.h
extern float u;
extern float du;
extern float t;


void adc_initialize();

#endif