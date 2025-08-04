#include <avr/io.h>
#include <util/delay.h>
#include <math.h>

#define SCL_CLK 400000L
#define BITRATE(TWSR)	((F_CPU/SCL_CLK)-16)/(2*pow(4,(TWSR&((1<<TWPS0)|(1<<TWPS1)))))

#define LCD_Addres 0x27
#define backlight_lcd 0x08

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

void i2c_Init(){
	TWBR=BITRATE(0x00);
	TWSR=(0<<TWPS1)|(0<<TWPS0);
}

void i2c_Start(){
	TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
	while(!(TWCR & (1 << TWINT)));
}

void i2c_Write(unsigned char data){
	TWDR=data;
	TWCR=(1<<TWINT)|(1<<TWEN);
	while (!(TWCR & (1<<TWINT)));
}

void i2c_Stop(){
	TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWSTO);
	while(!(TWCR & (1<<TWSTO)));
}

void lcd_i2c_cmd(unsigned char cmd){
	i2c_Start();
	i2c_Write((LCD_Addres << 1));
	i2c_Write(cmd);
	i2c_Stop();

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

int main(){
	int i;
	i2c_Init();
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
	}
}

