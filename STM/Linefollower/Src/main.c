#include <stdint.h>
#include "stm32g0xx.h"

#define AI0 ADC_CHSELR_CHSEL0
#define AI1 ADC_CHSELR_CHSEL1
#define AI2 ADC_CHSELR_CHSEL2
#define AI3 ADC_CHSELR_CHSEL3
#define AI4 ADC_CHSELR_CHSEL4
#define AI5 ADC_CHSELR_CHSEL5
#define AI6 ADC_CHSELR_CHSEL6

#define LD0_ON GPIOB -> BSRR |= GPIO_BSRR_BS4
#define LD0_OFF GPIOB -> BSRR |= GPIO_BSRR_BR4

#define LD1_ON GPIOB -> BSRR |= GPIO_BSRR_BS3
#define LD1_OFF GPIOB -> BSRR |= GPIO_BSRR_BR3

#define LD2_ON GPIOB -> BSRR |= GPIO_BSRR_BS2
#define LD2_OFF GPIOB -> BSRR |= GPIO_BSRR_BR2

#define LD3_ON GPIOB -> BSRR |= GPIO_BSRR_BS1
#define LD3_OFF GPIOB -> BSRR |= GPIO_BSRR_BR1

#define LD4_ON GPIOB -> BSRR |= GPIO_BSRR_BS0
#define LD4_OFF GPIOB -> BSRR |= GPIO_BSRR_BR0

#define LD5_ON GPIOB -> BSRR |= GPIO_BSRR_BS5
#define LD5_OFF GPIOB -> BSRR |= GPIO_BSRR_BR5

#define LD6_ON GPIOB -> BSRR |= GPIO_BSRR_BS6
#define LD6_OFF GPIOB -> BSRR |= GPIO_BSRR_BR6


#define L293_Enable GPIOA -> BSRR |= GPIO_BSRR_BS7
#define L293_Disable GPIOA -> BSRR |= GPIO_BSRR_BR7

#define FORWARD 0
#define BACKWARD 1

#define LEFT_MOTOR 0
#define RIGHT_MOTOR 1

void LED_Config(void);
void LED_Set(void);

void ADC_Config(void);
void ADC_Enable(void);
void ADC_Disable(void);
uint32_t ADC_Read(uint32_t channel);

void TIM1_Config(void);

void L293_Config(void);

void Motor_Speed(char motor, uint16_t speed_pwm, char direction);



int main(void)
{

	int error = 0;

	LED_Config();

	TIM1_Config();

	ADC_Config();
	ADC_Enable();

	L293_Config();

	L293_Enable;

	while(1){

		//Motor_Speed(RIGHT_MOTOR, 3600, FORWARD);
		//Motor_Speed(LEFT_MOTOR, 3600, FORWARD);

		LED_Set();

		if(ADC_Read(AI0) > 4000) error = -5;

		else if(ADC_Read(AI1) > 4000) error = -3;

		else if(ADC_Read(AI2) > 4000) error = -2;

		else if(ADC_Read(AI3) > 4000) error = 0;

		else if(ADC_Read(AI4) > 4000) error = 2;

		else if(ADC_Read(AI5) > 4000) error = 3;

		else if(ADC_Read(AI6) > 4000) error = 5;

		if(error < 0){
			error *= -1;
			Motor_Speed(RIGHT_MOTOR, 3500 + (error*1500), FORWARD);
			Motor_Speed(LEFT_MOTOR, 3500 - (error*500), FORWARD);
		}

		else{
		Motor_Speed(LEFT_MOTOR, 3500 + (error*1500), FORWARD);
		Motor_Speed(RIGHT_MOTOR, 3500 - (error*500), FORWARD);
		}
	}
}

void LED_Config(void){
	RCC -> IOPENR |= RCC_IOPENR_GPIOBEN;					//GPIOB clock enable

	GPIOB -> MODER &= ~(GPIO_MODER_MODE0_1);				//Output mode PA0
	GPIOB -> MODER &= ~(GPIO_MODER_MODE1_1);				//Output mode PA1
	GPIOB -> MODER &= ~(GPIO_MODER_MODE2_1);   				//Output mode PA2
	GPIOB -> MODER &= ~(GPIO_MODER_MODE3_1);				//Output mode PA3
	GPIOB -> MODER &= ~(GPIO_MODER_MODE4_1);				//Output mode PA4
	GPIOB -> MODER &= ~(GPIO_MODER_MODE5_1);				//Output mode PA5
	GPIOB -> MODER &= ~(GPIO_MODER_MODE6_1);				//Output mode PA6

}

void LED_Set(){
	if(ADC_Read(AI0) > 4000){
		LD0_ON;
	}
	else LD0_OFF;

	if(ADC_Read(AI1) > 4000) {
		LD1_ON;
	}
	else LD1_OFF;

	if(ADC_Read(AI2) > 4000){
		LD2_ON;
	}
	else LD2_OFF;

	if(ADC_Read(AI3) > 4000) {
		LD3_ON;
	}
	else LD3_OFF;

	if(ADC_Read(AI4) > 4000) {
		LD4_ON;
	}
	else LD4_OFF;

	if(ADC_Read(AI5) > 4000) {
		LD5_ON;
	}
	else LD5_OFF;

	if(ADC_Read(AI6) > 4000) {
		LD6_ON;
	}
	else LD6_OFF;
}

void ADC_Config(void){
	RCC -> IOPENR |= RCC_IOPENR_GPIOAEN; 					//GPIOA clock enable
	RCC -> APBENR2 |= RCC_APBENR2_ADCEN; 					//ADC clock enable
										 	 	 	 	 	//Default analog mode
										 	 	 	 	 	//Default no pull-up/pull-down
}

void ADC_Enable(void){
	ADC1 -> ISR |= ADC_ISR_ADRDY;							//Clear ADRDY
	ADC1 -> CR |= ADC_CR_ADEN;								//Enable ADC
	while((ADC1 -> ISR & ADC_ISR_ADRDY) == 0);				//Wait until ADC ready
}

void ADC_Disable(void){
	ADC1 -> CR |= ADC_CR_ADSTP;								//Stop ongoing conversion
	while((ADC1->CR & ADC_CR_ADSTP) != 0);					//Wait until ADSTP is reset by hardware(conversion is stopped)
	ADC1 -> CR |= ADC_CR_ADDIS;								//Disable ADC
	while((ADC1 -> CR & ADC_CR_ADEN) != 0);					//Wait until ADC is disabled
}

uint32_t ADC_Read(uint32_t channel){
	ADC1 -> CHSELR = 0;
	ADC1 -> CHSELR |= channel;								//Selection channel for conversion
	ADC1 -> CR |= ADC_CR_ADSTART;							//Start conversion
	while((ADC1 -> ISR & ADC_ISR_EOC) == 0);				//Wait until conversion is done
	return ADC1 -> DR;										//Return conversion data

}

void TIM1_Config(void){
	RCC -> IOPENR |= RCC_IOPENR_GPIOAEN;					//GPIOA clock enable
	RCC -> APBENR2 |= RCC_APBENR2_TIM1EN;					//TIM1 clock enable

	TIM1 -> PSC = 2 - 1; // 1MHz							//Clock prescaler PSC = (f_timer.clock/f_target) - 1 = (16 000 000 / 8 000 000) - 1 = 1
	TIM1 -> ARR = 10000; // 800Hz							//Auto reload value f_PWM = f_target/ARR = 8 000 000 / 10 000 = 800Hz

	TIM1 -> BDTR |= TIM_BDTR_MOE;							//Main output enable
	TIM1 -> CR1 |= TIM_CR1_CEN;								//Counter enable
	TIM1 -> EGR |= TIM_EGR_UG;								//Update generation

}

void L293_Config(void){
	RCC -> IOPENR |= RCC_IOPENR_GPIOAEN;					//GPIOA clock enable

	GPIOA -> MODER &= ~(GPIO_MODER_MODE7_1);				//Output mode PA7
}

void Motor_Speed(char motor, uint16_t speed_pwm, char direction){
	switch(motor){
		case 0:
			switch(direction){
				case 0:
					GPIOA -> MODER |= GPIO_MODER_MODE10_0;
					GPIOA -> MODER &= ~(GPIO_MODER_MODE10_1);
					GPIOA -> BSRR |= GPIO_BSRR_BR10;

					GPIOA -> MODER &= ~(GPIO_MODER_MODE11_0);
					GPIOA -> MODER |= GPIO_MODER_MODE11_1;
					GPIOA -> AFR[1] |= GPIO_AFRH_AFSEL11_1;

					TIM1 -> CCR4 = speed_pwm;
					TIM1 -> CCMR2 |= TIM_CCMR2_OC4M_1 | TIM_CCMR2_OC4M_2 | TIM_CCMR2_OC4PE;
					TIM1 -> CCER |= TIM_CCER_CC4E;
					break;

				case 1:
					GPIOA -> MODER |= GPIO_MODER_MODE11_0;
					GPIOA -> MODER &= ~(GPIO_MODER_MODE11_1);
					GPIOA -> BSRR |= GPIO_BSRR_BR11;

					GPIOA -> MODER &= ~(GPIO_MODER_MODE10_0);
					GPIOA -> MODER |= GPIO_MODER_MODE10_1;
					GPIOA -> AFR[1] |= GPIO_AFRH_AFSEL10_1;

					TIM1 -> CCR3 = speed_pwm;
					TIM1 -> CCMR2 |= TIM_CCMR2_OC3M_1 | TIM_CCMR2_OC3M_2 | TIM_CCMR2_OC3PE;
					TIM1 -> CCER |= TIM_CCER_CC3E;
					break;
			}
		break;
		case 1:
			switch(direction){
				case 0:
					GPIOA -> MODER |= GPIO_MODER_MODE8_0;
					GPIOA -> MODER &= ~(GPIO_MODER_MODE8_1);
					GPIOA -> BSRR |= GPIO_BSRR_BR8;

					GPIOA -> MODER &= ~(GPIO_MODER_MODE9_0);
					GPIOA -> MODER |= GPIO_MODER_MODE9_1;
					GPIOA -> AFR[1] |= GPIO_AFRH_AFSEL9_1;

					TIM1 -> CCR2 = speed_pwm;
					TIM1 -> CCMR1 |= TIM_CCMR1_OC2M_1 | TIM_CCMR1_OC2M_2 | TIM_CCMR1_OC2PE;
					TIM1 -> CCER |= TIM_CCER_CC2E;
					break;

				case 1:
					GPIOA -> MODER |= GPIO_MODER_MODE9_0;
					GPIOA -> MODER &= ~(GPIO_MODER_MODE9_1);
					GPIOA -> BSRR |= GPIO_BSRR_BR9;

					GPIOA -> MODER &= ~(GPIO_MODER_MODE8_0);
					GPIOA -> MODER |= GPIO_MODER_MODE8_1;
					GPIOA -> AFR[1] |= GPIO_AFRH_AFSEL8_1;

					TIM1 -> CCR1 = speed_pwm;
					TIM1 -> CCMR1 |= TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1PE;
					TIM1 -> CCER |= TIM_CCER_CC1E;
					break;
			}
		break;
	}
}
