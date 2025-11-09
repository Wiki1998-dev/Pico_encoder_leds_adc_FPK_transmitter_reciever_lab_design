#if ! defined __PWM_H
#define __PWM_H
#include "pico/stdlib.h"
#include <stdio.h>
#include "hardware/pwm.h" 



void lcd_cycle_pwm();
void lcd_init_pwm(uint16_t wrap, uint16_t chan_lvl);

#endif