#include <avr/io.h>
#include <util/delay.h>

#define RS PB1
#define E PB0
#define DB4 PD4
#define DB5 PD5
#define DB6 PD6
#define DB7 PD7

char data1;
char command1;
uint16_t w1;
uint16_t w2;
uint16_t w3;

void GLCD_Command(char command){
	command1 = command;
	PORTD = 0x00;
	PORTD = command;
	PORTB &= ~(1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(60);
	PORTB &= ~(1 << E);
	_delay_us(60);

	_delay_us(200);
	PORTD = 0x00;
	PORTD = command1 << 4;
	PORTB &= ~(1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(60);
	PORTB &= ~(1 << E);
	_delay_us(60);

}

void GLCD_Clear(void){
	GLCD_Command(0x01);
	_delay_ms(2);
	GLCD_Command(0x02);
	_delay_us(100);

}

void GLCD_Char(char data){
	data1 = data;
	PORTD = 0x00;
	PORTD = data;
	PORTB |= (1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(60);
	PORTB &= ~(1 << E);
	_delay_us(60);

	_delay_us(200);
	PORTD = 0x00;
	PORTD = data1 << 4;
	PORTB |= (1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(60);
	PORTB &= ~(1 << E);
	_delay_us(60);

}


void GLCD_String (char *str)
{
	int i;
	for(i=0;str[i]!=0;i++)
	{
		GLCD_Char (str[i]);
	}
}

void GLCD_Custom_Char(uint16_t w){
	w1 = w;
	w2 = w;
	w3 = w;
	PORTD = 0x00;
	PORTD = w >> 12;
	PORTB |= (1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(60);
	PORTB &= ~(1 << E);
	_delay_us(60);

	PORTD = 0x00;
	PORTD = w1 >> 8;
	PORTB |= (1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(60);
	PORTB &= ~(1 << E);
	_delay_us(60);

	PORTD = 0x00;
	PORTD = w2 >> 4;
	PORTB |= (1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(60);
	PORTB &= ~(1 << E);
	_delay_us(60);

	PORTD = 0x00;
	PORTD = w3 >> 0;
	PORTB |= (1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(60);
	PORTB &= ~(1 << E);
	_delay_us(60);

}
void GLCD_Init(void){
	_delay_ms(50);
	GLCD_Command(0x20); //Function Set
	_delay_us(110);
	GLCD_Command(0x20); //Function Set
	_delay_us(110);
	GLCD_Command(0x0C); // Display ON/OFF Control
	_delay_us(110);
	GLCD_Command(0x01); //Display Clear
	_delay_ms(20);
	GLCD_Command(0x04); //Entry Mode
	_delay_ms(20);

}







int main(void){
	DDRB |= (1 << RS);
	DDRB |= (1 << E);
	DDRD |= (1 << DB4);
	DDRD |= (1 << DB5);
	DDRD |= (1 << DB6);
	DDRD |= (1 << DB7);
	GLCD_Init();
	GLCD_Clear();
	GLCD_String("   Soldering        station");




	while(1){
	}
}
