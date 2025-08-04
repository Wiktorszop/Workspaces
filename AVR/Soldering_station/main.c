#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <avr/eeprom.h>
#include <util/delay.h>
#include <stdlib.h>
#include "glcd.h"
#include "Tip_power.h"


#define PWM PB1
#define BTN_400 (PINC & (1 << PINC3)) == (1 << PINC3)
#define BTN_350 (PINC & (1 << PINC2)) == (1 << PINC2)
#define BTN_300 (PINC & (1 << PINC1)) == (1 << PINC1)
#define ADC_voltage_reference (1 << REFS0) // AVCC with external capacitor at AREF pin
#define ADC_start_conversion (1 << ADSC);

#define DT PD2
#define CLK PD3

#define delay 500000
#define delta_temp 5
#define scaler 2.13
#define temp_300 300
#define temp_350 350
#define temp_400 400


uint16_t tip_temperature_PWM_tmp = 0;
volatile uint16_t tip_temperature_PWM = 300;
volatile uint8_t interupt = 0;
volatile uint32_t x_interrupt_for = 0;


void Pin_Set();
void set_temp_button(uint16_t temp);
void button_temp();
void PWM_Init();
void ADC_Init();
void Timer_Init();
void Logo_Init();
void set_temp_screen();
void save_temp_eeprom();
void Reading_Init();
void loop_screen_update();

uint16_t temperature_calibration(uint16_t analog_temperature);
uint8_t read_gray_code_from_encoder();
uint16_t temp_update();
uint16_t ADC_Read();


uint16_t ADC_Read() {
	ADMUX |= ADC_voltage_reference;
	ADCSRA |= ADC_start_conversion;
	while (!(ADCSRA & (1 << ADIF)));
	return (ADC);
}

void set_temp_button(uint16_t temp) {
	tip_temperature_PWM = temp;
	GLCD_GraphicMode(0);
	GLCD_Clear(0);
	GLCD_Set_Cursor(1, 1);
	GLCD_String_Int(tip_temperature_PWM);
	GLCD_Char(0xA1);
	GLCD_Char(0xE6);
	GLCD_GraphicMode(1);
}

void button_temp() {
	if ( BTN_300 || BTN_350 || BTN_400) {
		if (BTN_300) {
			set_temp_button(300);
			for (uint32_t x = 0; x < delay; x++) {
				if (BTN_300) {
					set_temp_button(temp_300);
					x = 0;
					while (BTN_300)
						;
				} else if (BTN_350) {
					set_temp_button(temp_350);
					x = 0;
					while (BTN_350)
						;
				} else if (BTN_400) {
					set_temp_button(temp_400);
					x = 0;
					while (BTN_400)
						;
				}
			}
		} else if (BTN_350) {
			set_temp_button(350);
			for (uint32_t x = 0; x < delay; x++) {
				if (BTN_300) {
					set_temp_button(temp_300);
					x = 0;
					while (BTN_300)
						;
				} else if (BTN_350) {
					set_temp_button(temp_350);
					x = 0;
					while (BTN_350)
						;
				} else if (BTN_400) {
					set_temp_button(temp_400);
					x = 0;
					while (BTN_400)
						;
				}
			}
		} else if (BTN_400) {
			set_temp_button(400);
			for (uint32_t x = 0; x < delay; x++) {
				if (BTN_300) {
					set_temp_button(temp_300);
					x = 0;
					while (BTN_300)
						;
				} else if (BTN_350) {
					set_temp_button(temp_350);
					x = 0;
					while (BTN_350)
						;
				} else if (BTN_400) {
					set_temp_button(temp_400);
					x = 0;
					while (BTN_400)
						;
				}
			}
		}
	}
}

uint16_t temperature_calibration(uint16_t analog_temperature){
	return analog_temperature/scaler;
}

inline void PWM_Init(){

	TCCR1A |= (1 << WGM10);
	TCCR1B |= (1 << WGM12);
	TCCR1A |= (1 << COM1A1) | (1 << COM1B1); //Ustawienie OC1A/OC1B na porównanie(wyjœcie stan wysoki)
	TCCR1B |= (1 << CS10); //Ustawienie zegara(w tym przypadku bez prescalera)
	OCR1A = 0; //PWM

}

inline void ADC_Init(){
	ADMUX |= ADC_voltage_reference;
	ADCSRA |= (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); //Za³¹cznie ADC, wybór prescalera
}

uint8_t read_gray_code_from_encoder()
{
 uint8_t val=0;

  if(!bit_is_clear(PIND, PD2))
	val |= (1<<1);

  if(!bit_is_clear(PIND, PD3))
	val |= (1<<0);

  return val;
}

inline void Timer_Init(){
	TCNT2=0x00;
	TCCR2B|=(1<<CS22)|(1<<CS21); //prescaller 256 ~122 przerwañ/s
	TIMSK2|=(1<<TOIE2);//W³¹cz Timer0 Overflow przerwania
}

inline void Pin_Set() { //Function for sets all glcd pins
	DDRB |= (1 << PWM);
	DDRD &= ~(1 << CLK);
	DDRD &= ~(1 << DT);
	PORTD |= (1 << CLK);
	PORTD |= (1 << DT);
}

inline void Logo_Init(){
	GLCD_Init();
	GLCD_GraphicMode(0);
	GLCD_Clear(0);
	GLCD_GraphicMode(1);
	GLCD_Clear(1);
	GLCD_DrawBitmap(img);
	_delay_ms(1000);
	GLCD_Clear(1);
	GLCD_Draw_Line(0, 0, 8, 0);
	GLCD_Draw_Line(0, 1, 0, 49);
	GLCD_Draw_Line(127, 1, 127, 49);
	GLCD_DrawBitmap_Temp(Temperatury);

	GLCD_GraphicMode(0);
	GLCD_Clear(0);
	GLCD_Set_Cursor(1, 1);
	GLCD_String_Int(350);
	GLCD_Char(0xA1);
	GLCD_Char(0xE6);
	GLCD_GraphicMode(1);
}

void set_temp_screen(){
	while (interupt) {
		for (x_interrupt_for = 0; x_interrupt_for < delay; x_interrupt_for++) {
			if (BTN_300) {
				set_temp_button(300);
				x_interrupt_for = 0;
				while (BTN_300);
			} else if (BTN_350) {
				set_temp_button(350);
				x_interrupt_for = 0;
				while (BTN_350);
			} else if (BTN_400) {
				set_temp_button(400);
				x_interrupt_for = 0;
				while (BTN_400);
			}
		}
		interupt = 0;
	}
}

inline void save_temp_eeprom(){
	if((tip_temperature_PWM_tmp != tip_temperature_PWM) && eeprom_is_ready()){
		eeprom_write_word(( uint16_t *) 1, tip_temperature_PWM);
		tip_temperature_PWM_tmp = tip_temperature_PWM;
		while(!eeprom_is_ready());
	}
}

inline void Reading_Init(){
	tip_temperature_PWM = eeprom_read_word(( uint16_t *) 1);
}

uint16_t temp_update(){
	static int temp;
	int tip_temperature_read;
	tip_temperature_read = ADC_Read(0);
	if((((tip_temperature_read < temp + delta_temp) || (tip_temperature_read > temp - delta_temp)))){
		temp = tip_temperature_read;
		return temp;
	}
	return 0;
}

void loop_screen_update(){
	GLCD_GraphicMode(0);
	GLCD_Clear(0);
	GLCD_Set_Cursor(1, 1);
	GLCD_String_Int(temperature_calibration(temp_update()));
	GLCD_Char(0xA1);
	GLCD_Char(0xE6);
	GLCD_GraphicMode(1);

	if (temperature_calibration(temp_update()) >= tip_temperature_PWM) 	Tip_Power(5);
	else if (temperature_calibration(temp_update()) >= tip_temperature_PWM*0.8) 	Tip_Power(4);
	else if (temperature_calibration(temp_update()) >= tip_temperature_PWM*0.6) 	Tip_Power(3);
	else if (temperature_calibration(temp_update()) >= tip_temperature_PWM*0.4) 	Tip_Power(2);
	else if(temperature_calibration(temp_update()) >= tip_temperature_PWM*0.2) 	Tip_Power(1);
}

int main(void) {
	cli(); // Wy³¹cznie przerwañ

	Pin_Set();
	PWM_Init();
	ADC_Init();
	Timer_Init();
	Logo_Init();
	Reading_Init();

	sei(); //W³¹czenie przerwañ
	_delay_ms(30);
	while (1) {
		_delay_ms(30);
		save_temp_eeprom();
		set_temp_screen();
		button_temp();
		loop_screen_update();

		OCR1A = tip_temperature_PWM*0.53;
		_delay_ms(400);

	}
}

ISR(TIMER2_OVF_vect){
	   uint8_t val_tmp = read_gray_code_from_encoder();
	   static uint8_t val = 0;

	   if(val != val_tmp)
	   {
		   if(((val==3 && val_tmp==1) || (val==0 && val_tmp==2)))
		   {
			    if(tip_temperature_PWM >= 480) tip_temperature_PWM = 480;
			    else{
			    tip_temperature_PWM += 5;
				set_temp_button(tip_temperature_PWM);
				x_interrupt_for = 0;
				interupt = 1;
			    }
		   }
		   else if(((val==2 && val_tmp==0) || (val==1 && val_tmp==3)))
		   {
			    if(tip_temperature_PWM <= 90) tip_temperature_PWM = 90;
			    else{
			    tip_temperature_PWM -= 5;
				set_temp_button(tip_temperature_PWM);
				x_interrupt_for = 0;
				interupt = 1;
			    }
		   }
		   val = val_tmp;
	   }
}



