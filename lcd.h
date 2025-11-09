#if ! defined __LCD_H
#define __LCD_H
//Konstanten
#define CONTR 0
#define RS 3
#define RW 2
#define E 1
#define D4 4
#define D5 5
#define D6 6
#define D7 7
//Funktionsdeklarationen
void lcd_init(void);
void lcd_writeNibble(char wNibble);
void lcd_writeByte(char wByte);
void lcd_writeCommand(char wCommand);
void lcd_writeData(char wData);
void lcd_print(char *str);
void lcd_locate(int row, int col);
#endif