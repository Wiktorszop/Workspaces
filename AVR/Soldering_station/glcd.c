#include "glcd.h"

#define RS PB4
#define E PB3
#define DB4 PD4
#define DB5 PD5
#define DB6 PD6
#define DB7 PD7

static void GLCD_Pin_Set() { //Function for sets all glcd pins
	DDRB |= (1 << RS);
	DDRB |= (1 << E);
	DDRD |= (1 << DB4);
	DDRD |= (1 << DB5);
	DDRD |= (1 << DB6);
	DDRD |= (1 << DB7);
}

void GLCD_Command(uint8_t command) { //Function for set display controller, for example address where we would like start displaying text
	uint8_t command1;
	command1 = command;
	PORTD = 0x00;
	PORTD = command;
	PORTB &= ~(1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(80);
	PORTB &= ~(1 << E);
	_delay_us(80);

	PORTD = 0x00;
	PORTD = (command1 << 4);
	PORTB &= ~(1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(80);
	PORTB &= ~(1 << E);
	_delay_us(80);
}

void GLCD_Char(uint8_t data) { //Function for writing data
	uint8_t data1;
	data1 = data;

	PORTD = 0x00;
	PORTD = data;
	PORTB |= (1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(80);
	PORTB &= ~(1 << E);
	_delay_us(80);

	PORTD = 0x00;
	PORTD = (data1 << 4);
	PORTB |= (1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(80);
	PORTB &= ~(1 << E);
	_delay_us(80);

}

void GLCD_String_Big(uint8_t *str) //Function for displaying string characters
{
	int i;
	for (i = 0; str[i] != 0; i++) {
		GLCD_Char(0xA3);
		GLCD_Char(0xB0 + str[i] - 48);
	}
}

void GLCD_String(uint8_t *str) //Function for displaying string characters
{
	int i;
	for (i = 0; str[i] != 0; i++) {
		GLCD_Char(str[i]);
	}
}

void GLCD_Custom_Char(uint8_t w) { //Function for displaying custom characters like "logo".
	uint8_t w1 = (w << 4);
	PORTD = 0x00;
	PORTD = w;
	PORTB |= (1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(80);
	PORTB &= ~(1 << E);
	_delay_us(80);

	PORTD = 0x00;
	PORTD = w1;
	PORTB |= (1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(80);
	PORTB &= ~(1 << E);
	_delay_us(80);

}

void GLCD_Custom_Char_Bitmap(uint8_t w) {
	uint8_t w1;
	w1 = w;

	PORTD = 0x00;
	PORTD = w;
	PORTB |= (1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(80);
	PORTB &= ~(1 << E);
	_delay_us(80);

	PORTD = 0x00;
	PORTD = (w1 << 4);
	PORTB |= (1 << RS);
	PORTB &= ~(1 << E);
	PORTB |= (1 << E);
	_delay_us(80);
	PORTB &= ~(1 << E);
	_delay_us(80);
}
void GLCD_Init(void) { //GLCD initialization
	GLCD_Pin_Set();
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
	//GLCD_Command(0x02); // Scroll or RAM Address Select
	//_delay_us(110);

}

void GLCD_GraphicMode(uint8_t bool) //Function to turn on/off graphic mode
{
	if (bool == 1) {
		GLCD_Command(0x20); //8 bit mode
		_delay_ms(1);
		GLCD_Command(0x24); //Extended instructions
		_delay_ms(1);
		GLCD_Command(0x26); //enable graphics
		_delay_ms(1);
	} else if (bool == 0) {
		GLCD_Command(0x20); //8 bit mode
		_delay_ms(1);
	}
}

void GLCD_Clear(uint8_t bool) { //Function for clearing display. First if clearing display in graphical mode, second in normal mode
	if (bool == 1) {
		uint8_t x, y, n;
		for (x = 0; x < 16; x++) {
			for (y = 0; y < 64; y++) {
				if (y < 32) {
					GLCD_Command(0x80 | y);
					GLCD_Command(0x80 | x);
					for (n = 0; n < 2; n++) {
						GLCD_Custom_Char(0x00);
					}
				} else {
					GLCD_Command(0x80 | (y - 32));
					GLCD_Command(0x88);
					for (n = 0; n < 2; n++) {
						GLCD_Custom_Char(0x00);
					}
				}

			}

		}
	} else {
		GLCD_Command(0x01);
		_delay_ms(2);
		GLCD_Command(0x02);
	}
}

void GLCD_Draw_Line(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1) { // Function for drawing line in display
	if (y0 == y1) {
		//GLCD_Command(0x80 | y0);
		//GLCD_Command(0x80 | x0);
		uint8_t k, n;
		uint16_t z = x1 - x0;
		for (k = 0; k < z; k++) {
			if (y0 < 32) {
				GLCD_Command(0x80 | y0);
				GLCD_Command(0x80 | k);
				for (n = 0; n < 2; n++) {
					GLCD_Custom_Char(0xFF);
				}
			} else {
				GLCD_Command(0x80 | (y0 - 32));
				GLCD_Command(0x88 | k);
				for (n = 0; n < 2; n++) {
					GLCD_Custom_Char(0xFF);
				}
			}
		}
	} else if (x0 == x1) {
		uint16_t m, n;
		m = 0;
		n = 0;
		m = x0 / 16;

		n = x0 % 16;
		GLCD_Command(0x80 | y0);
		GLCD_Command(0x80 | m);
		uint8_t k;
		uint16_t z = y1 - y0;
		for (k = 0; k < z; k++) {
			if (k < 32) {
				GLCD_Command(0x80 | k);
				GLCD_Command(0x80 | m);
				if (n < 8) {
					GLCD_Custom_Char(0x80 >> n);
					GLCD_Custom_Char(0x00);

				} else {
					GLCD_Custom_Char(0x00);
					GLCD_Custom_Char(0x80 >> (n - 8));
				}
			} else {
				GLCD_Command(0x80 | (k - 32));
				GLCD_Command(0x88 | m);
				if (n < 8) {
					GLCD_Custom_Char(0x80 >> n);
					GLCD_Custom_Char(0x00);

				} else {
					GLCD_Custom_Char(0x00);
					GLCD_Custom_Char(0x80 >> (n - 8));
				}
			}
		}
	}

}

void GLCD_String_Int(uint16_t variable) { //Function for displaying variable int, only for tests
	int x = variable;
	char buffer[33];

	itoa(x, buffer, 10);
	GLCD_String_Big(buffer);

}

void GLCD_DrawBitmap(const uint8_t *image) {
	int i, k, n = 0, m = 0;
	for (n = 0; n < 64; n++) {
		if (n < 32) {
			for (k = 0; k < 8; k++) {
				GLCD_Command(0x80 | n);
				GLCD_Command(0x80 | k);
				for (i = 0; i < 2; i++) {
					GLCD_Custom_Char_Bitmap(pgm_read_byte(&img[m]));
					m += 1;

				}
			}
		} else {
			for (k = 0; k < 8; k++) {
				GLCD_Command(0x80 | (n - 32));
				GLCD_Command(0x88 | k);
				for (i = 0; i < 2; i++) {
					GLCD_Custom_Char_Bitmap(pgm_read_byte(&img[m]));
					m += 1;
				}
			}

		}
	}
}

void GLCD_DrawBitmap_Temp(const uint8_t *image) {
	int i, k, n = 0, m = 0;
	for (n = 0; n < 16; n++) {
		for (k = 0; k < 8; k++) {
			GLCD_Command(0x80 | (n + 16));
			GLCD_Command(0x88 | k);
			for (i = 0; i < 2; i++) {
				GLCD_Custom_Char_Bitmap(pgm_read_byte(&Temperatury[m]));
				m += 1;

			}
		}
	}
}

void GLCD_Set_Cursor(uint8_t x, uint8_t y) {
	switch (x) {
	case 0:
		y |= 0x80;
		break;
	case 1:
		y |= 0x90;
		break;
	case 2:
		y |= 0x88;
		break;
	case 3:
		y |= 0x98;
		break;
	}

	GLCD_Command(y);
}
