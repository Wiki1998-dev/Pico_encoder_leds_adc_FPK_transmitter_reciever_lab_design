#include "lcd.h"
#include "pwm.h"


void lcd_init_pwm(uint16_t wrap, uint16_t chan_lvl) 
{
    uint slice_num = pwm_gpio_to_slice_num(0); // map GPIO pin 0 to PWM slice
    uint chan = pwm_gpio_to_channel(0); // map GPIO pin 0 to PWM channel
    
    gpio_set_function(0, GPIO_FUNC_PWM); // set GPIO pin 0 to PWM function
    
    pwm_set_wrap(slice_num, wrap); // set wrap value for PWM
    pwm_set_chan_level(slice_num, chan, chan_lvl); // set duty cycle for PWM channel
    pwm_set_enabled(slice_num, true); // enable PWM signal
}

void lcd_cycle_pwm()
 {
    // Initialize LCD and print initial message
    lcd_init();
    lcd_print("PWM Demo");
    gpio_set_function(0, GPIO_FUNC_PWM); // set GPIO pin 0 to PWM function
    for (int duty_cycle=0; duty_cycle<=100 ; duty_cycle+=5)
    {
      uint slice_num = pwm_gpio_to_slice_num(0);  
      int k= slice_num * duty_cycle/100.0;
      pwm_set_wrap(slice_num, 31250); // set wrap value for PWM
      uint16_t chan_lvl= 31250*k;
      uint chan = pwm_gpio_to_channel(0);
      pwm_set_chan_level(slice_num, chan, chan_lvl);
      pwm_set_enabled(slice_num, true); // enable PWM signal
      sleep_ms(50);
    }
     

    

 }