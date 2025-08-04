#include <avr/io.h>
#include <util/delay.h>

int main(void){
	DDRB |= (1 << PB5); //Ustawienie wyjœcia na pinie PB5 port B
	DDRB &= ~(1 << PB4); //Ustawienie wejœcia na pinie PB4 port B
	PORTB |= (1 << PB4); //Ustawienie rezystora podci¹gaj¹cego na pinie PB4 port B
	while(1){
 								//Migaj¹ca dioda
  	  	 PORTB |= (1 << PB5); 	//Ustawienie stanu wysokiego na pinie PB5
		_delay_ms(1000);
		PORTB &= ~(1 << PB5);   //Ustawienie stanu niskiego na pinie PB5
		_delay_ms(1000);


/*		if(!(PINB & (1 << PB4))) PORTB |= (1 << PB5); //Po zwarciu PB4 do masy za³¹czy nam diode
		else PORTB &= ~(1 << PB5); //Rozwarcie PB4 wy³¹czy diode
*/
								//Dzia³a jak w³¹cznik on/off
/*		if(!(PINB & (1 << PB4))){
			PORTB ^= (1 << PB5);
			while(!(PINB & (1 << PB4)));
		}
*/
	}
}



/* DDRx - rejestry kierunku
 * PORTx - rejestry wyjœciowe
 * PINx - rejestry wejœciowe
 */
