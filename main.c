#include <stdlib.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/pwm.h"
#include "stdio.h"
#include "led.h"
#include "lcd.h"
#include "pwm.h"
#include "encoder.h"
#include "hardware/adc.h"
#include "adc.h"
#include "SPI.h"
#include "transceiver.h"
#include "rfm69c.h"
#include <string.h>
Packet Recieved;
int main()
{ 

  // Initialization
  led_init();
  lcd_init();
  stdio_usb_init();
  sleep_ms(500);
  encoder_init();
  transceiver_init();
  sleep_ms(2000);
  
  printf("Initilization finished");

  int i=0;
  saved_char= 'A';
  char text[17];
  lcd_writeData(saved_char);
  lcd_writeCommand(0x10); // Set cursor left
  Packet Recieved;

  sleep_ms(50);
  lcd_writeData('B');
  long_press=0;
  short_press=0;

  RFM_RxMode();
  sleep_ms(100);

  while(true)
  {
    
    if(rotateleft==1)
    {
      rotateleft=0;
      lcd_writeData(saved_char);
        lcd_writeCommand(0x10); // Set cursor left


    }
    if(rotateright==1)
    {
      rotateright=0;
      lcd_writeData(saved_char);
      lcd_writeCommand(0x10); // Set cursor left

    }
    if(short_press==1)
    {
      short_press=0;
      lcd_writeData(saved_char);
      text[i]=saved_char;
      i++;
      // Go to next character
    
    }
    if(long_press==1)
    {
      long_press=0;
      printf("%s\n", text);
      // Sending


      RFM_StandbyMode();
      sleep_ms(10);
      RFM_Send(sendID ,text);
      RFM_TxMode();
  
      while(Mode!=TX) {}

      RFM_StandbyMode();
      sleep_ms(50);
      RFM_RxMode();
      printf("Send");

    }

    if (Mode == RX)
    {
      
      Mode= STANDBY;
      printf("Received");
      Recieved =RFM_GetRxPacket();
      sleep_ms(200);

      lcd_print(Recieved.messageText);
    }
  }   
}