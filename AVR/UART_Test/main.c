#include <avr/io.h>
#include <util/delay.h>

#define BAUD_PRESCALE (((F_CPU / (USART_BAUDRATE * 16UL))) - 1) //Wzór z dokumentacji

void USART_Init(unsigned int USART_BAUDRATE)
{
/*Ustawienie prêdkoœci transmisji */
UBRR0H |= (BAUD_PRESCALE>>8);
UBRR0L |= (BAUD_PRESCALE);
/*Ustawienie uC na wysy³anie i odbieranie */
UCSR0B |= (1<<TXEN0)|(1<<RXEN0);
/* 8-bit  (tutaj ustawiamy czy ma pracowac w trybie synchornicznym czy asynchronicznym oraz bity stopu itp...))*/
UCSR0C |= (UCSZ01 << 1) | (UCSZ00 << 1);
}

unsigned char USART_Receive(void)
{
/* Czekanie a¿ zostan¹ przes³ane dane */
while (!(UCSR0A & (1<<RXC0)));
/* Zwracanie wartoœci z bufora */
return UDR0;
}

void USART_Transmit(unsigned char data)
{
/* Czekanie a¿ bufor siê opró¿ni */
while (!(UCSR0A & (1<<UDRE0)));
/* Wstawianie danych do bufora */
UDR0 = data;
}

void UART_SendString(char *str)
{
	unsigned char j=0;

	while (str[j]!=0)
	{
		USART_Transmit(str[j]);
		j++;
	}
}

int main()
{
	unsigned char c;
	USART_Init(9600);

	UART_SendString("Witamy z Atmegi");
	while(1)
	{
		c=USART_Receive();
		if(c == 'w') UART_SendString("elo");
	}
}
