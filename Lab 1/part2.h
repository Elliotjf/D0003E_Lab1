#ifndef PART2_H_
#define PART2_H_

#include <stdint.h>

void lcd_special_on(uint8_t reg_index, uint8_t bit_index);
void lcd_special_off(uint8_t reg_index, uint8_t bit_index);
void lcd_special_toggle(uint8_t reg_index, uint8_t bit_index);
void blink(void);


#endif /* PART2_H_ */