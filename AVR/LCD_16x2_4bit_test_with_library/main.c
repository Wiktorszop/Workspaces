#include <avr/io.h>
#include <util/delay.h>
#include "Libraries/LCD16x2_4bit_library/LCD16x2_4bit.h"

uint8_t x = 0;

int main(void){
	LCD_Init();
	while(1){
		for(int i = 0; i < 100; i++){
			LCD_String_xy(1, 0, "Petla for");
			LCD_WriteInt(x, 2);
			x += 1;
			_delay_ms(100);
			LCD_Clear();
		}
		if(x >= 10)  x = 0;
	}
}
