#include "adc.h"
#include <stdlib.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/adc.h"
#include "lcd.h"
#include "stdio.h"


float u = 0.0f;
float du = 0.0f;
float t = 0.0f;
void adc_initialize()
{
    
    lcd_init;
    adc_init();
    adc_set_temp_sensor_enabled(true);
    adc_select_input(4);
    printf("temperaturesensor initialized");
    while(true)
    {   
        u = adc_read();
        u = 3.3/4096*u;
        du = u - 0.706;
        t = 27 + du/0.001721;
        printf("%f \n", t);
        sleep_ms(100);

    }
}



