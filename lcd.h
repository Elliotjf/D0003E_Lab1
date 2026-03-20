#ifndef LCD_H
#define LCD_H

#include <stdint.h>

void lcd_init(void);
void writeChar(char ch, int pos);
void writeLong(long i);

#endif