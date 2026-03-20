#include <avr/io.h>
#include <stdint.h>
#include "lcd_common.h"
#include "part3.h"

#define SEG1_REG  0
#define SEG1_BIT  6

#define SEG2_REG  1
#define SEG2_BIT  1

void button(void)
{
	uint8_t state = 0;

	DDRB &= ~(1 << PB7);

	PORTB |= (1 << PB7);

	lcd_set_bit(SEG1_REG, SEG1_BIT, 1);
	lcd_set_bit(SEG2_REG, SEG2_BIT, 0);

	while (1)
	{
		while (PINB & (1 << PB7))
		{
		}

		state = !state;
		lcd_set_bit(SEG1_REG, SEG1_BIT, !state);
		lcd_set_bit(SEG2_REG, SEG2_BIT, state);

		while ((PINB & (1 << PB7)) == 0)
		{
		}
	}
}