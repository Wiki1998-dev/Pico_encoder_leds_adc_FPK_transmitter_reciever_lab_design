#if ! defined __ENCODER_H
#define __ENCODER_H
#include "pico/stdlib.h"


#define ENC_A 9
#define ENC_B 8
#define ENC_SW 10
#define INT2 20//EXTERNAL INTERRUPT INT2 AT PIN 20
//initialisation for transeiver with pin GPIO 20 = interrupt detection of rising edge

extern int increment;
extern bool rotateleft;
extern bool rotateright;
extern bool saved;
extern char saved_char;
extern unsigned long press_time;
extern unsigned long last_time;
extern unsigned long start_time;
extern unsigned long stop_time;
extern unsigned long bounce_time1;
extern unsigned long last_time1;
extern bool short_press;
extern bool long_press;
extern int position;


void encoder_init(void);
void irq_handler_rotary(uint gpio, uint32_t events);


#endif
