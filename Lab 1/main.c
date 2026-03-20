#include <avr/io.h>
#include "lcd_common.h"
#include "part1.h"
#include "part2.h"
#include "part3.h"
#include "part4.h"

void cpu_init(void)
{
    CLKPR = 0x80;
    CLKPR = 0x00;
}

int main(void)
{
	long current_prime = 5000;
	
    cpu_init();
    lcd_init();
	lcd_clear_all();

	//PART 1
	//primes();
	
	//PART 2
	//blink();
	
	//PART 3
	//button();

	/*while (1)
	{
		
	}*/
	
	/*blink_init_p4();
	button_init_p4();
	

    while (1)
    {
	    current_prime = next_prime_p4(current_prime);
	    writeLong(current_prime);

	    blink_update_p4();
	    button_update_p4();
    }*/
}
