#if ! defined __LED_H
#define __LED_H
#include "pico/stdlib.h"
//Konstanten
#define LED1 11
#define LED2 14
#define LED3 15
//Funktionsdeklarationen
void led_init();
void led_green(uint led_number);
void led_red(uint led_number);
void led_toggle(uint8_t led_number);
void led_debugging_green(uint8_t error_code);
void led_debugging_red(uint8_t error_code);
#endif