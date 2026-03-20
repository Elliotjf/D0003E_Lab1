#include <avr/io.h>
#include <stdint.h>
#include "lcd_common.h"
#include "part2.h"

#define BLINK_REG   0
#define BLINK_BIT   2
#define HALF_TICKS  15625 

void blink(void)
{
	uint16_t next;

	TCCR1A = 0;
	TCCR1B = (1 << CS12);

	lcd_set_bit(BLINK_REG, BLINK_BIT, 0);

	next = TCNT1 + HALF_TICKS;

	while (1)
	{
		while ((uint16_t)(TCNT1 - next) >= 0x8000)
		{
		}

		lcd_toggle_bit(BLINK_REG, BLINK_BIT);
		next += HALF_TICKS;
	}
}