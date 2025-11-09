#include "led.h"
#include "encoder.h"
#include "transceiver.h"
#include "encoder.h"
// Define variables once here
int increment = 0;
bool rotateleft = false;
bool rotateright = false;
bool saved = false;
char saved_char = 0;
unsigned long press_time = 0;
unsigned long last_time = 0;
unsigned long start_time = 0;
unsigned long stop_time = 0;
unsigned long bounce_time1 = 0;
unsigned long last_time1 = 0;
bool short_press = false;
bool long_press = false;
int position = 0;
void irq_handler_rotary(uint gpio, uint32_t events) 
{
   led_red(1);
   static bool button_pressed = 0; // flag indicating whether the button is currently pressed

   // Fuer drehen. turning
  if (gpio == ENC_A)
  {
    led_red(2);

    uint32_t current_time1 = to_ms_since_boot(get_absolute_time());
    uint32_t bounce_time = current_time1-last_time1;

if (bounce_time > 100)
{
    last_time1 = current_time1;
    if (gpio_get(ENC_B)== 1) 
    {  rotateright=1;
        if( saved_char == 'Z')
        {
            saved_char == 'A';
        }
        else
        {
            saved_char++; // increment current character
        }
    }
    if(gpio_get(ENC_B)== 0)
    {
        rotateleft=1;
        if( saved_char == 'A')
        {
            saved_char == 'Z';
        }
        else
        {
            saved_char--; // decrement current character
        }
    }
    
} 
  }

  // Druecken, Pressed
  if (gpio ==ENC_SW)
  {
       uint32_t current_time = to_ms_since_boot(get_absolute_time());
       uint32_t press_time = current_time-last_time;
       if(press_time > 75)
        {
             last_time = current_time;
            if(button_pressed==0)  
            {
               
                button_pressed=1;
                start_time= to_ms_since_boot(get_absolute_time());
            }
            else
            {
                button_pressed=0;
                stop_time= to_ms_since_boot(get_absolute_time());
                if((stop_time -start_time ) < 2000)
                {
                    position++;
                    short_press=1;
                }
                else 
                {
                    long_press=1;
                    position=0;
                    led_green(2);
                    
                    saved=2;
                    
                }
            }
        }        
    }
    if  (gpio ==INT2)
    {
        printf("%d \n", Mode);
        printf("Interrupt");
        Mode = RFM_GetMode();
    }
}
void encoder_init(void)
{
 
    gpio_init(ENC_A);
    gpio_init(ENC_B);
    gpio_init(ENC_SW);


    // set the enA and enB pins as inputs with pull-up resistors enabled
    gpio_set_dir(ENC_A, GPIO_IN);
    gpio_set_dir(ENC_B, GPIO_IN);
    gpio_set_dir(ENC_SW, GPIO_IN);

    gpio_pull_up(ENC_A);
    gpio_pull_up(ENC_B);
    gpio_pull_up(ENC_SW);


    // gpio_set_irq_enabled(10, GPIO_IRQ_EDGE_RISE, true);
    gpio_set_irq_enabled_with_callback(ENC_SW, GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL , true, &irq_handler_rotary);
    gpio_set_irq_enabled(ENC_A,GPIO_IRQ_EDGE_FALL , true);
    
    saved_char = 'A';
    bounce_time1=0;
    last_time1 = to_ms_since_boot(get_absolute_time());
    last_time  = to_ms_since_boot(get_absolute_time());  
}


