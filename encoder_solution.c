#include "encoder.h"
#include "led.h"

//Defines für GPIO des Drehimpulsgeber

#define ENC_A 9
#define ENC_B 8
#define ENC_SW 10

uint32_t startZeit;
uint32_t stoppZeit;
uint32_t lastTime;
uint32_t lastTime1;



void encoder_init(void)
{
    gpio_init(ENC_A);
    gpio_init(ENC_B);
    gpio_init(ENC_SW);

    gpio_set_dir(ENC_A, GPIO_IN);
    gpio_set_dir(ENC_B, GPIO_IN);
    gpio_set_dir(ENC_SW, GPIO_IN);

    gpio_pull_up(ENC_A);
    gpio_pull_up(ENC_B);
    gpio_pull_up(ENC_SW);

    gpio_set_irq_enabled_with_callback(ENC_A, GPIO_IRQ_EDGE_FALL, true, &irq_handler_rotary);
    gpio_set_irq_enabled(ENC_SW, GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL, true);    
    
    lastTime  = to_ms_since_boot(get_absolute_time());  
    lastTime1  = to_ms_since_boot(get_absolute_time());  
    buchstabenCnt=0;
}

void irq_handler_rotary(uint gpio)
{
    led_red(1);
    static bool tasterGedrueckt =0;
    if(gpio==ENC_A)
    {
        uint32_t currentTime1 = to_ms_since_boot(get_absolute_time());
        uint32_t prellZeit1 = currentTime1-lastTime1;
        if(prellZeit1>= 75)
        {
            lastTime1 = currentTime1;
            if(gpio_get(ENC_B)== 1)    // Im Uhrzeigersinn
            {
                buchstabenCnt++;
                if(buchstabenCnt > 25) buchstabenCnt=0;
            }

            if(gpio_get(ENC_B)== 0)    // Gegen Uhrzeigersinn
            {
                buchstabenCnt--;
                if(buchstabenCnt <= 0) buchstabenCnt=25;
            }
        }
    }
    
    else if(gpio==ENC_SW)
    {
        uint32_t currentTime = to_ms_since_boot(get_absolute_time());
        uint32_t prellZeit = currentTime-lastTime;
       
        if(prellZeit>= 100)
        {
             lastTime = currentTime;
            if(tasterGedrueckt==0)  
            {
               
                tasterGedrueckt=1;
                startZeit= to_ms_since_boot(get_absolute_time());
            }
            else
            {
                tasterGedrueckt=0;
                stoppZeit= to_ms_since_boot(get_absolute_time());
                if((stoppZeit-startZeit) < 2000)
                {
                    kurzGedrueckt=1;
                }
                else 
                {
                    langGedrueckt=1;
                    led_green(2);
                }
            }
        }        
     }
}