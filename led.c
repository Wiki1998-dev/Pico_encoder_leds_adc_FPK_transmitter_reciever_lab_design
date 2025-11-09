#include "led.h"
#include <stdlib.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

void led_init(){
    gpio_init(LED1);
    gpio_set_dir(LED1, true);
    gpio_init(LED2);
    gpio_set_dir(LED2, true);
    gpio_init(LED3);
    gpio_set_dir(LED3, true);
}
void led_green(uint led_number){
    switch(led_number){
        case 1: gpio_put(LED1, false); break;
        case 2: gpio_put(LED2, false); break;
        case 3: gpio_put(LED3, false); break;
        default: break;
    }
    
}
void led_red(uint led_number){
    switch(led_number){
        case 1: gpio_put(LED1, true); break;
        case 2: gpio_put(LED2, true); break;
        case 3: gpio_put(LED3, true); break;
        default: break;
    }
}

void led_toggle(uint8_t led_number){
    switch(led_number){
        case 1: gpio_put(LED1, !gpio_get(LED1)); break;
        case 2: gpio_put(LED2, !gpio_get(LED2)); break;
        case 3: gpio_put(LED3, !gpio_get(LED3)); break;
        default: break;
    }
    
}

void led_debugging_green(uint8_t error_code){
    switch (error_code)
    {
    case 0: led_red(1); led_red(2); led_red(3); break;
    case 1: led_red(1); led_red(2); led_green(3); break;
    case 2: led_red(1); led_green(2); led_red(3); break;
    case 3: led_red(1); led_green(2); led_green(3); break;
    case 4: led_green(1); led_red(2); led_red(3); break;
    case 5: led_green(1); led_red(2); led_green(3); break;
    case 6: led_green(1); led_green(2); led_red(3); break;
    case 7: led_green(1); led_green(2); led_green(3); break;
    default: break;
    }
}

void led_debugging_red(uint8_t error_code){
    switch (error_code)
    {
    case 0: led_green(1); led_green(2); led_green(3); break;
    case 1: led_green(1); led_green(2); led_red(3); break;
    case 2: led_green(1); led_red(2); led_green(3); break;
    case 3: led_green(1); led_red(2); led_red(3); break;
    case 4: led_red(1); led_green(2); led_green(3); break;
    case 5: led_red(1); led_green(2); led_red(3); break;
    case 6: led_red(1); led_red(2); led_green(3); break;
    case 7: led_red(1); led_red(2); led_red(3); break;
    default: break;
    }
}