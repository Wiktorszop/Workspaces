/*
 * LCD16x2_4bit.h
 *
*/
#define LCD_Dir  DDRD			/* Define LCD data port direction */
#define LCD_Port PORTD			/* Define LCD data port */
#define RS PD0				/* Define Register Select pin */
#define EN PD1 				/* Define Enable signal pin */
		//Pin RW pod³¹czony do masy!
void LCD_Command( unsigned char cmnd );
void LCD_Char( unsigned char data );
void LCD_Init ();
void LCD_String (char *str);
void LCD_String_xy (char row, char pos, char *str);
void LCD_Clear();
void LCD_WriteInt(int val,unsigned int field_length);


