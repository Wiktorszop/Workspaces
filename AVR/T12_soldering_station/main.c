#include <avr/io.h>
#include <util/delay.h>

#define SCL PB2
#define SDA PB0

#define LCD_Addres 0x27
#define backlight_lcd 0x08

void i2c_init();
void i2c_start();
void i2c_stop();
void i2c_transfer();
void i2c_Write(unsigned char cmd);
void lcd_command_i2c(unsigned char cmd);
void lcd_data_i2c(unsigned char data);
void lcd_string_i2c(char *str);
void lcd_init_i2c();
void i2c_ack();

unsigned char Battery[] = {
	0b01110,0b11011,0b10001,0b10001,0b10001,0b10001,0b10001,0b11111,
	0b01110,0b11011,0b10001,0b10001,0b10001,0b10001,0b11111,0b11111,
	0b01110,0b11011,0b10001,0b10001,0b10001,0b11111,0b11111,0b11111,
	0b01110,0b11011,0b10001,0b10001,0b11111,0b11111,0b11111,0b11111,
	0b01110,0b11011,0b10001,0b11111,0b11111,0b11111,0b11111,0b11111,
	0b01110,0b11111,0b11111,0b11111,0b11111,0b11111,0b11111,0b11111,
	0b11000,0b01100,0b00110,0b11111,0b11111,0b00110,0b01100,0b11000,
	0b01010,0b10101,0b01010,0b10101,0b01010,0b10101,0b01010,0b10101

};


void i2c_ack()
{
  DDRB&=~(1<<SDA);  //Change direction of SDA to receive acknowledge bit
  USISR|=(1<<USICNT3)|(1<<USICNT2)|(1<<USICNT1); //Set counter to 1110 to force it to overflow when ACK bit is received
  i2c_transfer();   //Byte transmission
  DDRB |= (1<<SDA);
}

void i2c_init(){

	USICR |= (1 << USIWM1) | (1 << USICS1) | (1 << USICLK);
	USISR |= (1 << USISIF) | (1 << USIOIF) | (1 << USIPF) | (1 << USIDC);

	DDRB |= (1 << SDA) | (1 << SCL);
	PORTB |= (1 << SCL) | (1 << SDA);
	USIDR |= 0x80;
}

void i2c_start(){

	PORTB &= ~(1 << SDA);
	_delay_us(1);
	PORTB &= ~(1 << SCL);
	_delay_us(1);
	PORTB |= (1 << SDA);
	while(!(USISR & (1 << USISIF)));
	USIDR = 0x00;
	USISR |= (1 << USISIF);
}

void i2c_stop(){
	PORTB |= (1 << SDA);
	_delay_us(1);
	PORTB |= (1 << SCL);
	USIDR |= 0x80;
	_delay_us(1);
}

void i2c_Write(unsigned char cmd){
	USIDR = cmd;
	i2c_transfer();
}

void lcd_i2c_cmd(unsigned char cmd){
	i2c_start();
	i2c_Write((LCD_Addres << 1));
	i2c_ack();
	i2c_Write(cmd);
	i2c_ack();
	i2c_stop();

}

void i2c_transfer(){

	while(!(USISR&(1<<USIOIF))){
	  _delay_us(1);
	  USICR|=(1<<USITC);
	  _delay_us(1);
	  USICR|=(1<<USITC);
	  }
	  _delay_us(1);
	  USISR|=(1<<USIOIF);      //Clear overflow flag
}

void lcd_command_i2c(unsigned char cmd){
	unsigned char temporary = 0x00;

	temporary = (cmd & 0xF0) | backlight_lcd;
	temporary |=  (0x04);
	lcd_i2c_cmd(temporary);
	_delay_us(1);
	temporary &= ~(0x04);
	lcd_i2c_cmd(temporary);

	_delay_us(200);

	temporary = ((0x0F & cmd) << 4) | backlight_lcd;
	temporary |= (0x04);
	lcd_i2c_cmd(temporary);
	_delay_us(1);
	temporary &= ~(0x04);
	lcd_i2c_cmd(temporary);
	_delay_ms(2);
}


void lcd_data_i2c(unsigned char data){
	unsigned char temporary = 0x00;

	temporary = (data & 0xF0) | backlight_lcd;
	temporary |=  (0x05);
	lcd_i2c_cmd(temporary);
	_delay_us(1);
	temporary &= ~(0x04);
	lcd_i2c_cmd(temporary);

	_delay_us(200);

	temporary = ((0x0F & data) << 4) | backlight_lcd;
	temporary |= (0x05);
	lcd_i2c_cmd(temporary);
	_delay_us(1);
	temporary &= ~(0x04);
	lcd_i2c_cmd(temporary);
	_delay_ms(2);
}

void lcd_string_i2c(char *str){
	int i;
	for(i = 0; str[i] != '\0'; i ++){
		lcd_data_i2c(str[i]);
	}
}

void lcd_init_i2c(){

	_delay_ms(20);
	lcd_command_i2c(0x02);
	lcd_command_i2c(0x28);
	lcd_command_i2c(0x0C);
	lcd_command_i2c(0x06);
	lcd_command_i2c(0x01);
	_delay_ms(2);
}


int main(void){

	int i;
	i2c_init();
	_delay_ms(10);
	lcd_init_i2c();

	lcd_command_i2c(0x40);
	for(i = 0; i < 64; i++){
		lcd_data_i2c(Battery[i]);
	}
	lcd_command_i2c(0x80);
	lcd_data_i2c(0b00000000);
	lcd_data_i2c(0b00000001);
	lcd_data_i2c(0b00000010);
	lcd_data_i2c(3);
	lcd_data_i2c(4);
	lcd_data_i2c(5);
	lcd_data_i2c(6);
	lcd_data_i2c(7);

	lcd_command_i2c(0xC0);
	lcd_string_i2c("Atmega LCD--I2C");


	while(1){
		return 0;
	}
}
