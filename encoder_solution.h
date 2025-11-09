# if !defined __ENCODER_H
#define __ENCODER_H

#include "pico/stdlib.h"

//bool tasterGedrueckt;
bool kurzGedrueckt;
bool langGedrueckt;

volatile int8_t buchstabenCnt;

void encoder_init(void);
void irq_handler_rotary(uint gpio);


#endif