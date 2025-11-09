#include "lcd.h"
#include <stdlib.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"

void lcd_init(void){

    //Display-Pins als Ausgang schalten
    gpio_init(RS);
    gpio_set_dir(RS, true);
    gpio_init(RW);
    gpio_set_dir(RW, true);
    gpio_init(E);
    gpio_set_dir(E, true);
    gpio_init(D4);
    gpio_set_dir(D4, true);
    gpio_init(D5);
    gpio_set_dir(D5, true);
    gpio_init(D6);
    gpio_set_dir(D6, true);
    gpio_init(D7);
    gpio_set_dir(D7, true);

    //50ms warten
    sleep_ms(50);

    //8-Bit Modus
    lcd_writeCommand(0x3);
    sleep_ms(5);
    lcd_writeCommand(0x3);
    sleep_ms(5);
    lcd_writeCommand(0x3);
    sleep_ms(5);

    //4-Bit Modus
    lcd_writeCommand(0x2);
    sleep_ms(5);

    //Display wählen
    lcd_writeCommand(0x28);
    sleep_ms(5);

    //Display aktivieren
    lcd_writeCommand(0x0f);
    sleep_ms(5);
}

void lcd_writeNibble(char wNibble){
    // wNibble: (a b c d)
    gpio_put(E, true);
    gpio_put(D7, (wNibble & 0x08));
    gpio_put(D6, (wNibble & 0x04));
    gpio_put(D5, (wNibble & 0x02));
    gpio_put(D4, (wNibble & 0x01));
    gpio_put(E, false);

    sleep_ms(5);
}

void lcd_writeByte(char wByte){
    sleep_ms(5);
    // wByte: (0 0 0 0 a b c d)
    char char1 = (wByte >> 4) & 0xF;
    char char2 = wByte & 0xF;
    lcd_writeNibble(char1);
    lcd_writeNibble(char2);
}

void lcd_writeCommand(char wCommand){
    sleep_ms(5);
    //RS-Bit auf 0 für Kommando
    gpio_put(RS, false);
    lcd_writeByte(wCommand);
    sleep_ms(5);
}

void lcd_writeData(char wData){
    sleep_ms(5);
    //RS-Bit auf 1 für Daten
    gpio_put(RS, true);
    lcd_writeByte(wData);
    sleep_ms(5);
}

void lcd_print(char *str){
    int i = 0;
    while(str[i] != '\0'){
        lcd_writeData(str[i]);
        i = i+1;
    }
}

void lcd_locate(int row, int col)
{
    if (row==1)
    { 
        lcd_writeCommand(0x80 | col);
    }
    else{ 
       lcd_writeCommand(0x80 | (0x40 + col));
    }
}