#include <avr/io.h>
#include <stdint.h>
#include "lcd_common.h"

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

void lcd_init(void)
{
    LCDCRB = (1 << LCDCS) |
             (1 << LCDMUX1) |
             (1 << LCDMUX0) |
             (1 << LCDPM2) |
             (1 << LCDPM1) |
             (1 << LCDPM0);

    LCDFRR = (1 << LCDCD2) |
             (1 << LCDCD1) |
             (1 << LCDCD0);

    LCDCCR = (1 << LCDCC3) |
             (1 << LCDCC2) |
             (1 << LCDCC1) |
             (1 << LCDCC0);

    LCDCRA = (1 << LCDEN) |
             (1 << LCDAB);
}

void lcd_clear_all(void)
{
    LCDDR0  = 0;
    LCDDR1  = 0;
    LCDDR2  = 0;
    LCDDR3  = 0;

    LCDDR5  = 0;
    LCDDR6  = 0;
    LCDDR7  = 0;
    LCDDR8  = 0;

    LCDDR10 = 0;
    LCDDR11 = 0;
    LCDDR12 = 0;
    LCDDR13 = 0;

    LCDDR15 = 0;
    LCDDR16 = 0;
    LCDDR17 = 0;
    LCDDR18 = 0;
}

void lcd_set_bit(uint8_t reg_index, uint8_t bit_index, uint8_t value)
{
    volatile uint8_t *reg = lcd_reg_ptr(reg_index);

    if (reg == 0)
        return;

    if (value)
        *reg |= (1 << bit_index);
    else
        *reg &= ~(1 << bit_index);
}

void lcd_toggle_bit(uint8_t reg_index, uint8_t bit_index)
{
    volatile uint8_t *reg = lcd_reg_ptr(reg_index);

    if (reg == 0)
        return;

    *reg ^= (1 << bit_index);
}