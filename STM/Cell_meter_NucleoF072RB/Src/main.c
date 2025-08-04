#include <stdint.h>
#include <stdio.h>
#include "stm32f0xx.h"

#define CC_charge_ON (GPIOA->BSRR |= GPIO_BSRR_BR_0)	//PA0
#define CC_charge_OFF (GPIOA->BSRR |= GPIO_BSRR_BS_0)	//PA0

#define CV_charge_ON (GPIOA->BSRR |= GPIO_BSRR_BS_1)	//PA1
#define CV_charge_OFF (GPIOA->BSRR |= GPIO_BSRR_BR_1)	//PA1

#define CC_discharge_ON (GPIOA->BSRR |= GPIO_BSRR_BR_7)	//PA7
#define CC_discharge_OFF (GPIOA->BSRR |= GPIO_BSRR_BS_7)//PA7

#define DAC0_SEL_CC_charge (GPIOA->BSRR |= GPIO_BSRR_BS_6) //Analog switch DAC0 -> CC circuit
#define DAC0_SEL_CV_charge (GPIOA->BSRR |= GPIO_BSRR_BR_6) //Analog switch DAC0 -> CV circuit

#define trigger_DAC0_CVCC_charge (DAC -> SWTRIGR |= DAC_SWTRIGR_SWTRIG1)
#define trigger_DAC1_CC_discharge (DAC -> SWTRIGR |= DAC_SWTRIGR_SWTRIG2)

#define DAC_min_value 0
#define DAC_max_value 255

#define charge_Mode 0
#define discharge_Mode 1
#define ESR_measurement 2


float read_current(char type_ch_dischg);
float read_VBATT();
void set_chg_Current(float current);
void set_ch_Voltage(float voltage);
void set_disch_Current(float current);
void set_DAC_voltage(char typeCV_CC, char channel);

void battery_task(char chg_dischg_ESR, float current, float end_Voltage);

void init(void);
void RCC_Config(void);
void GPIO_Config(void);
void DAC_Config(void);

void ADC_Init(void);
void ADC_enable(void);
void ADC_disable(void);
uint16_t ADC_Read(void);

void UART2_Config(void);
void Print_string(char *str);

int main(void)
{

	init();
	//battery_task(charge_Mode, 1.0+0.132, 0);

	//ADC_Init();
	//ADC_Calibration();
	//ADC_enable();
	//float x = 0;
	//x = (ADC_Read()*3.3/4095.0) * 1.5;
	//ADC_disable();

	CC_charge_OFF;
	CV_charge_ON;
	DAC0_SEL_CV_charge;
	DAC -> DHR8R1 = 0;
	DAC -> SWTRIGR |= DAC_SWTRIGR_SWTRIG1 | DAC_SWTRIGR_SWTRIG2;
	DAC -> DHR8R1 = 10;
	DAC -> SWTRIGR |= DAC_SWTRIGR_SWTRIG1 | DAC_SWTRIGR_SWTRIG2;
	DAC -> DHR8R1 = 20;
	DAC -> SWTRIGR |= DAC_SWTRIGR_SWTRIG1 | DAC_SWTRIGR_SWTRIG2;
	DAC -> DHR8R1 = 40;
	//set_chg_Current(0.333);
	//CC_discharge_OFF;
	//set_disch_Current(1.5);
	DAC -> SWTRIGR |= DAC_SWTRIGR_SWTRIG1 | DAC_SWTRIGR_SWTRIG2;

	while(1){
	}
}

void battery_task(char chg_dischg_ESR, float current, float end_Voltage){

	CC_charge_OFF;
	CV_charge_OFF;
	CC_discharge_OFF;

	switch(chg_dischg_ESR){
		case 0:
			DAC0_SEL_CC_charge;
			set_chg_Current(current);
			trigger_DAC0_CVCC_charge;
			CC_charge_ON;
			break;
		case 2:
			DAC0_SEL_CC_charge;
			set_chg_Current(current);
			trigger_DAC0_CVCC_charge;
			CC_charge_ON;
			break;

	}
}

void init(void){
	RCC_Config();
	DAC_Config();
	GPIO_Config();

	CC_charge_OFF;
	CV_charge_OFF;
	CC_discharge_OFF;
}

void RCC_Config(void){
	RCC -> AHBENR |= RCC_AHBENR_GPIOAEN; //GPIOA clock enable
	RCC -> APB1ENR |= RCC_APB1ENR_DACEN; //DAC clock enable
}

void GPIO_Config(void){
	GPIOA -> MODER |= GPIO_MODER_MODER0_0 | GPIO_MODER_MODER1_0 | GPIO_MODER_MODER7_0 | GPIO_MODER_MODER6_0;
	GPIOA -> MODER |= GPIO_MODER_MODER4_0 | GPIO_MODER_MODER4_1; //GPIOA4 DAC Output - Analog mode
	GPIOA -> MODER |= GPIO_MODER_MODER5_0 | GPIO_MODER_MODER5_1; //GPIOA5 DAC Output - Analog mode
}

void DAC_Config(void){

	DAC -> CR |= DAC_CR_TSEL1_0 | DAC_CR_TSEL1_1 | DAC_CR_TSEL1_2 | DAC_CR_TEN1 | DAC_CR_EN1 | DAC_CR_BOFF1
			   | DAC_CR_TSEL2_0 | DAC_CR_TSEL2_1 | DAC_CR_TSEL2_2 | DAC_CR_TEN2 | DAC_CR_EN2 | DAC_CR_BOFF2; //Enable, software trigger DAC, buffer disable

	DAC -> DHR8R1 = DAC_max_value; //Init values for DAC0(CC and CV - charging)
	DAC -> DHR8R2 = DAC_max_value; //Init values for DAC1(DC load - discharging)
	//In CC mode max value means zero current, in CV mode min value means min voltage on regulator output

	DAC -> SWTRIGR |= DAC_SWTRIGR_SWTRIG1 | DAC_SWTRIGR_SWTRIG2; //Set DAC output
}

void set_chg_Current(float current){
	uint8_t DAC1_Value = DAC_max_value;
	DAC1_Value = (-2550*(current-1.5))/14;
	DAC -> DHR8R1 = DAC1_Value;
}

void set_disch_Current(float current){
	uint8_t DAC1_Value = DAC_max_value;
	DAC1_Value = (-2550*(current-1.5))/14;
	DAC -> DHR8R2 = DAC1_Value;
}

void ADC_Init(void){
	RCC -> AHBENR |= RCC_AHBENR_GPIOAEN;					//Clock enable for A port
	GPIOA -> MODER |= GPIO_MODER_MODER0;					//Analog pin mode
	GPIOA -> PUPDR &= ~(GPIO_PUPDR_PUPDR0);					//No pull-up/down

	RCC -> APB2ENR |= RCC_APB2ENR_ADCEN;					//Clock enable for ADC

	ADC1 -> SMPR |= ADC_SMPR_SMP_0 | ADC_SMPR_SMP_2;

}

void ADC_enable(void){
	ADC1 -> ISR |= ADC_ISR_ADRDY;							//Clear ADRDY
	ADC1 -> CR |= ADC_CR_ADEN;								//Enable ADC
	while((ADC1 -> ISR & ADC_ISR_ADRDY) == 0);				//Wait until ADC ready

}

void ADC_disable(void){
	ADC1 -> CR |= ADC_CR_ADSTP;								//Stop ongoing conversion
	while((ADC1->CR & ADC_CR_ADSTP) != 0);					//Wait until ADSTP is reset by hardware(conversion is stopped)
	ADC1 -> CR |= ADC_CR_ADDIS;								//Disable ADC
	while((ADC1 -> CR & ADC_CR_ADEN) != 0);					//Wait until ADC is disabled

}

			////PA0 analog read////
uint16_t ADC_Read(void){
	ADC1 -> CHSELR |= ADC_CHSELR_CHSEL3;					//Selection channel for conversion
	ADC1 -> CR |= ADC_CR_ADSTART;							//Start conversion
	while((ADC1 -> ISR & ADC_ISR_EOC) == 0);				//Wait until conversion is done
	return ADC1 -> DR;										//Return conversion data

}

void UART2_Config(void){
	RCC -> AHBENR |= RCC_AHBENR_GPIOAEN;

	//TX-PA2//
	GPIOA -> MODER |= GPIO_MODER_MODER2_1;
	GPIOA -> AFR[0] |= 1 << 8;

	//RX-PA3//
	GPIOA -> MODER |= GPIO_MODER_MODER3_1;
	GPIOA -> OTYPER |= GPIO_OTYPER_OT_3;
	GPIOA -> AFR[0] |= 1 << 12;

	RCC -> APB1ENR |= RCC_APB1ENR_USART2EN;

	USART2 -> BRR = 8000000/9600;

	USART2 ->CR1 |= USART_CR1_UE;

	USART2 -> CR1 |= USART_CR1_TE | USART_CR1_RE;


}

void Print_string(char *str){
	for (int i = 0; str[i] != 0; i++) {
		USART2 -> TDR = str[i];
		while(!(USART2 -> ISR & USART_ISR_TXE));
	}
	USART2 -> TDR = '\n';
	while(!(USART2 -> ISR & USART_ISR_TXE));
}
