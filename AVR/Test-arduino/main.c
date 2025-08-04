#include <util/delay.h>
#include <avr/io.h>

#define LED_TOGGLE 	PORTB ^= (1 << PB5);

int main(void)
{
	DDRB |= (1 << PB5);
    while (1)
    {
    	LED_TOGGLE;
    	_delay_ms(100);

    }
}
