#include "Tip_power.h"

void Tip_Power_Clear(uint8_t y) {
	for (int n = 0; n < y; n++) {
		if (n < 22) {
			GLCD_Command(0x80 + 10 + n);
			GLCD_Command(0x80 + 6);
			for (int m = 0; m < 2; m++) {
				GLCD_Custom_Char(0x00);
				GLCD_Custom_Char(0x00 + m);
			}
		} else {
			GLCD_Command(0x80 + 14 + n - 32);
			GLCD_Command(0x88 + 6);
			for (int m = 0; m < 2; m++) {
				GLCD_Custom_Char(0x00);
				GLCD_Custom_Char(0x00 + m);
			}
		}
	}
}

void Tip_Power(uint8_t power) {
	switch (power) {
	case 1:
		Tip_Power_Clear(24);
		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 5 - n);
			GLCD_Command(0x88 + 7);
			GLCD_Custom_Char(0x03);
			GLCD_Custom_Char(0xE1);
		}
		break;

	case 2:
		Tip_Power_Clear(18);
		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 5 - n);
			GLCD_Command(0x88 + 7);
			GLCD_Custom_Char(0x03);
			GLCD_Custom_Char(0xE1);
		}

		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 28 + n);
			GLCD_Command(0x80 + 7);
			GLCD_Custom_Char(0x3F);
			GLCD_Custom_Char(0xE1);

		}
		break;

	case 3:
		Tip_Power_Clear(12);
		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 5 - n);
			GLCD_Command(0x88 + 7);
			GLCD_Custom_Char(0x03);
			GLCD_Custom_Char(0xE1);
		}

		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 28 + n);
			GLCD_Command(0x80 + 7);
			GLCD_Custom_Char(0x3F);
			GLCD_Custom_Char(0xE1);

		}

		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 25 - n);
			GLCD_Command(0x80 + 7);
			GLCD_Custom_Char(0xFF);
			GLCD_Custom_Char(0xE1);

		}
		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 25 - n);
			GLCD_Command(0x80 + 6);
			GLCD_Custom_Char(0x00);
			GLCD_Custom_Char(0x03);

		}
		break;

	case 4:
		Tip_Power_Clear(6);
		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 5 - n);
			GLCD_Command(0x88 + 7);
			GLCD_Custom_Char(0x03);
			GLCD_Custom_Char(0xE1);
		}

		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 28 + n);
			GLCD_Command(0x80 + 7);
			GLCD_Custom_Char(0x3F);
			GLCD_Custom_Char(0xE1);

		}

		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 25 - n);
			GLCD_Command(0x80 + 7);
			GLCD_Custom_Char(0xFF);
			GLCD_Custom_Char(0xE1);

		}
		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 25 - n);
			GLCD_Command(0x80 + 6);
			GLCD_Custom_Char(0x00);
			GLCD_Custom_Char(0x03);

		}

		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 19 - n);
			GLCD_Command(0x80 + 7);
			GLCD_Custom_Char(0xFF);
			GLCD_Custom_Char(0xE1);

		}
		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 19 - n);
			GLCD_Command(0x80 + 6);
			GLCD_Custom_Char(0x00);
			GLCD_Custom_Char(0x3F);

		}
		break;

	case 5:
		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 5 - n);
			GLCD_Command(0x88 + 7);
			GLCD_Custom_Char(0x03);
			GLCD_Custom_Char(0xE1);
		}

		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 28 + n);
			GLCD_Command(0x80 + 7);
			GLCD_Custom_Char(0x3F);
			GLCD_Custom_Char(0xE1);

		}

		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 25 - n);
			GLCD_Command(0x80 + 7);
			GLCD_Custom_Char(0xFF);
			GLCD_Custom_Char(0xE1);

		}
		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 25 - n);
			GLCD_Command(0x80 + 6);
			GLCD_Custom_Char(0x00);
			GLCD_Custom_Char(0x03);

		}

		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 19 - n);
			GLCD_Command(0x80 + 7);
			GLCD_Custom_Char(0xFF);
			GLCD_Custom_Char(0xE1);

		}
		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 19 - n);
			GLCD_Command(0x80 + 6);
			GLCD_Custom_Char(0x00);
			GLCD_Custom_Char(0x3F);

		}

		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 13 - n);
			GLCD_Command(0x80 + 7);
			GLCD_Custom_Char(0xFF);
			GLCD_Custom_Char(0xE1);
		}

		for (int n = 0; n < 4; n++) {
			GLCD_Command(0x80 + 13 - n);
			GLCD_Command(0x80 + 6);
			GLCD_Custom_Char(0x03);
			GLCD_Custom_Char(0xFF);
		}
		break;
	}
}
