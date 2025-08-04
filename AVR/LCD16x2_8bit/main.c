#include <avr/io.h>			/* Include AVR std. library file */
#include <util/delay.h>			/* Include inbuilt defined Delay header file */

#define LCD_Dir  DDRD			/* Define LCD data port direction */
#define LCD_Port PORTD			/* Define LCD data port */
#define RS PB0				/* Define Register Select pin */
#define EN PB1 				/* Define Enable signal pin */
							//Pin RW pod³¹czony do masy!

void LCD_Command( unsigned char cmnd )
{
	LCD_Port = cmnd; /* sending upper nibble */
	PORTB &= ~ (1<<RS);		/* RS=0, command reg. */
	PORTB |= (1<<EN);		/* Enable pulse */
	_delay_us(1);
	PORTB &= ~ (1<<EN);
	_delay_ms(3);

}


void LCD_Char( unsigned char data )
{
	LCD_Port = data; /* sending upper nibble */
	PORTB |= (1<<RS);		/* RS=1, data reg. */
	PORTB|= (1<<EN);
	_delay_us(1);
	PORTB &= ~ (1<<EN);
	_delay_ms(1);

}

void LCD_Init (void)			/* LCD Initialize function */
{
	LCD_Dir = 0xFF;			/* Make LCD port direction as o/p */
	DDRB = 0x03;
	_delay_ms(20);			/* LCD Power ON delay always >15ms */

	LCD_Command (0x38);		/* Initialization of 16X2 LCD in 8bit mode */
	LCD_Command (0x0C);		/* Display ON Cursor OFF */
	LCD_Command (0x06);		/* Auto Increment cursor */
	LCD_Command (0x01);		/* Clear display */
	LCD_Command (0x80);

}


void LCD_String (char *str)		/* Send string to LCD function */
{
	int i;
	for(i=0;str[i]!=0;i++)		/* Send each char of string till the NULL */
	{
		LCD_Char (str[i]);
	}
}

void LCD_String_xy (char row, char pos, char *str)	/* Send string to LCD with xy position */
{
	if (row == 0 && pos<16)
	LCD_Command((pos & 0x0F)|0x80);	/* Command of first row and required position<16 */
	else if (row == 1 && pos<16)
	LCD_Command((pos & 0x0F)|0xC0);	/* Command of first row and required position<16 */
	LCD_String(str);		/* Call LCD string function */
}

void LCD_Clear()
{
	LCD_Command (0x01);		/* Clear display */
	LCD_Command (0x80);		/* Cursor at home position */
}

int main()
{

	LCD_Init();			/* Initialization of LCD*/
	LCD_String("  ATMEGA  328P");	/* Write string on 1st line of LCD*/
	LCD_Command(0xC0);		/* Go to 2nd line*/
	LCD_String("  AVR--ECLIPSE");	/* Write string on 2nd line*/
	while(1);

	}
