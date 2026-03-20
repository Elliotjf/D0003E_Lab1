#include <avr/io.h>
#include <stdint.h>
#include "lcd_common.h"
#include "part4.h"

#define BLINK_REG   3
#define BLINK_BIT   0
#define HALF_TICKS  15625

#define SEG1_REG    13
#define SEG1_BIT    0
#define SEG2_REG    18
#define SEG2_BIT    0

static uint16_t blink_next;
static uint8_t button_state = 0;
static uint8_t last_pb7 = 1;

void blink_init_p4(void)
{
	TCCR1A = 0;
	TCCR1B = (1 << CS12);

	lcd_set_bit(BLINK_REG, BLINK_BIT, 0);
	blink_next = TCNT1 + HALF_TICKS;
}

void blink_update_p4(void)
{
	if ((uint16_t)(TCNT1 - blink_next) < 0x8000)
	{
		lcd_toggle_bit(BLINK_REG, BLINK_BIT);
		blink_next += HALF_TICKS;
	}
}

void button_init_p4(void)
{
	DDRB &= ~(1 << PB7);
	PORTB |= (1 << PB7);

	button_state = 0;
	last_pb7 = 1;

	lcd_set_bit(SEG1_REG, SEG1_BIT, 1);
	lcd_set_bit(SEG2_REG, SEG2_BIT, 0);
}

void button_update_p4(void)
{
	uint8_t current_pb7 = (PINB & (1 << PB7)) ? 1 : 0;

	if (last_pb7 == 1 && current_pb7 == 0)
	{
		button_state = !button_state;
		lcd_set_bit(SEG1_REG, SEG1_BIT, !button_state);
		lcd_set_bit(SEG2_REG, SEG2_BIT, button_state);
	}

	last_pb7 = current_pb7;
}

int is_prime_p4(long i)
{
	long n;

	if (i < 2)
	return 0;

	for (n = 2; n < i; n++)
	{
		if (i % n == 0)
		return 0;
	}

	return 1;
}

long next_prime_p4(long current)
{
	long i = current + 1;

	while (!is_prime_p4(i))
	i++;

	return i;
}