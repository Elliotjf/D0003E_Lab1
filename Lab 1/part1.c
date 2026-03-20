#include <avr/io.h>
#include <stdint.h>
#include <stdlib.h>
#include "part1.h"
#include "lcd_common.h"

static const uint16_t digit_font[10] =
{
	/* 0 */ 0x1551,
	/* 1 */ 0x0110,
	/* 2 */ 0x1E11,
	/* 3 */ 0x1B11,
	/* 4 */ 0x0B50,
	/* 5 */ 0x1B41,
	/* 6 */ 0x1F41,
	/* 7 */ 0x0111,
	/* 8 */ 0x1F51,
	/* 9 */ 0x1B51
};

static volatile uint8_t* lcd_reg_ptr(uint8_t reg_index)
{

	
	switch (reg_index)
    {
        case 0:  return &LCDDR0;
        case 1:  return &LCDDR1;
        case 2:  return &LCDDR2;
        case 3:  return &LCDDR3;

        case 5:  return &LCDDR5;
        case 6:  return &LCDDR6;
        case 7:  return &LCDDR7;
        case 8:  return &LCDDR8;

        case 10: return &LCDDR10;
        case 11: return &LCDDR11;
        case 12: return &LCDDR12;
        case 13: return &LCDDR13;

        case 15: return &LCDDR15;
        case 16: return &LCDDR16;
        case 17: return &LCDDR17;
        case 18: return &LCDDR18;

        default: return 0;
    }
}

void lcd_write_scc(uint16_t scc, int pos)
{
    volatile uint8_t *r0;
    volatile uint8_t *r1;
    volatile uint8_t *r2;
    volatile uint8_t *r3;

    uint8_t nib0 =  scc        & 0x0F;   // LCDDRx
    uint8_t nib1 = (scc >> 4)  & 0x0F;   // LCDDRx+5
    uint8_t nib2 = (scc >> 8)  & 0x0F;   // LCDDRx+10
    uint8_t nib3 = (scc >> 12) & 0x0F;   // LCDDRx+15

    if (pos < 0 || pos > 5)
        return;


    uint8_t x = pos / 2;
    uint8_t shift = (pos % 2) ? 4 : 0;

    r0 = lcd_reg_ptr(x);
    r1 = lcd_reg_ptr(x + 5);
    r2 = lcd_reg_ptr(x + 10);
    r3 = lcd_reg_ptr(x + 15);

    if (!r0 || !r1 || !r2 || !r3)
        return;

    *r0 &= ~(0x0F << shift);
    *r1 &= ~(0x0F << shift);
    *r2 &= ~(0x0F << shift);
    *r3 &= ~(0x0F << shift);

    *r0 |= (nib0 << shift);
    *r1 |= (nib1 << shift);
    *r2 |= (nib2 << shift);
    *r3 |= (nib3 << shift);
}

void writeChar(char ch, int pos)
{
	if (pos < 0 || pos > 5)
		return;
		
	if (ch >= '0' && ch <= '9')
	{
		lcd_write_scc(digit_font[ch - '0'], pos);
	}
	else
	{
		lcd_write_scc(0x0000, pos);
	}
}

void writeLong(long i)
{
	char buf[16];
	int len = 0;
	int start;
	int pos;
	
	ltoa(i, buf, 10);
	
	while (buf[len] != '\0')
		len++;
    lcd_write_scc(0x0000, 0);
    lcd_write_scc(0x0000, 1);
    lcd_write_scc(0x0000, 2);
    lcd_write_scc(0x0000, 3);
    lcd_write_scc(0x0000, 4);
    lcd_write_scc(0x0000, 5);
	
	if (len > 6)
		start = len - 6;
	else
		start = 0;
		
	pos = 6 - (len - start);
	
	while (buf[start] != '\0' && pos < 6)
	{
		writeChar(buf[start], pos);
		start++;
		pos++;
	}
}
	
	int is_prime(long i)
	{
		long n;
		
		if (i < 2)
			return 0;
			
		for (n = 2; n < 1; n++)
		{
			if (i % n == 0)
				return 0;
		}
		
		return 1;
	}
	
	void primes(void)
	{
		long i = 2;
		
		while (1)
		{
			if (is_prime(i))
				writeLong(i);
				
			i++;
		}
	}

