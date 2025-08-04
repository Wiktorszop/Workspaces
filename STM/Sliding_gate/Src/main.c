#include <stdint.h>
#include "stm32g0xx.h"
#include "pins.h"

#define relay_delay 200

void Init(void);
void GPIO_Config(void);
void Interrupt_Config(void);

void Test_device(void);

void Relay_open_on(void);
void Relay_open_off(void);
void Gate_open(void);

void Relay_close_on(void);
void Relay_close_off(void);
void Gate_close(void);

void Receivers_FAULT(void);
void IS_FAULT(void);

void delay(uint32_t time_ms);
void SysTick_Handler(void);

volatile uint32_t ticks;
volatile uint8_t IS_fault_var = 0;

int main(void)
{
	Init();


	while(1){
		//Test_device();
		if(RECEIVER1 && !(OPEN_endstop) && !(IS1) && !(RECEIVER2) && !(RECEIVER3) && !(RECEIVER4) && !(IS_fault_var)){
			Gate_open();
		}
		else if(RECEIVER2 && !(CLOSE_endstop) && !(IS2) && !(RECEIVER1) && !(RECEIVER3) && !(RECEIVER4) && !(IS_fault_var)){
			Gate_close();
		}
		else if(RECEIVER3 && !(OPEN_endstop) && !(IS1) && !(RECEIVER1) && !(RECEIVER2) && !(RECEIVER4) && !(IS_fault_var)){
			delay(1000);
			while(RECEIVER3 && !(OPEN_endstop) && !(IS1)){
				if(IS_fault_var) IS_FAULT();
				Relay_open_on();
			}
			Relay_open_off();
		}
		else if(RECEIVER4 && !(CLOSE_endstop) && !(IS2) && !(RECEIVER1) && !(RECEIVER2) && !(RECEIVER3) && !(IS_fault_var)){
			delay(1000);
			while(RECEIVER4 && !(CLOSE_endstop) && !(IS2)){
				if(IS_fault_var) IS_FAULT();
				Relay_close_on();
			}
			Relay_close_off();
		}
		else if(IS_fault_var){
			IS_FAULT();
		}
		else{
			RELAY_LAMP_OFF;
			RELAY_LEFT1_OFF;
			RELAY_LEFT2_OFF;
			RELAY_RIGHT1_OFF;
			RELAY_RIGHT2_OFF;
			IS_FAULT();
		}
	}
}

void Init(void){
	SysTick_Config(8000000 / 1000);
	GPIO_Config();
	Interrupt_Config();
	delay(500);
	LED_GOOD_OFF;
	RELAY_LAMP_OFF;
	RELAY_LEFT1_OFF;
	RELAY_LEFT2_OFF;
	RELAY_RIGHT1_OFF;
	RELAY_RIGHT2_OFF;
	Receivers_FAULT();
	IS_FAULT();
	LED_GOOD_ON;

}

void Test_device(void){
	LED_GOOD_ON;
	for(uint32_t x = 0; x < 1000000; x++){}
	LED_GOOD_OFF;
	for(uint32_t x = 0; x < 1000000; x++){}
	LED_FAULT_ON;
	for(uint32_t x = 0; x < 1000000; x++){}
	LED_FAULT_OFF;
	for(uint32_t x = 0; x < 1000000; x++){}
	RELAY_LEFT1_ON;
	for(uint32_t x = 0; x < 1000000; x++){}
	RELAY_LEFT1_OFF;
	for(uint32_t x = 0; x < 1000000; x++){}
	RELAY_LEFT2_ON;
	for(uint32_t x = 0; x < 1000000; x++){}
	RELAY_LEFT2_OFF;
	for(uint32_t x = 0; x < 1000000; x++){}
	RELAY_RIGHT1_ON;
	for(uint32_t x = 0; x < 1000000; x++){}
	RELAY_RIGHT1_OFF;
	for(uint32_t x = 0; x < 1000000; x++){}
	RELAY_RIGHT2_ON;
	for(uint32_t x = 0; x < 1000000; x++){}
	RELAY_RIGHT2_OFF;
	for(uint32_t x = 0; x < 1000000; x++){}
	RELAY_LAMP_ON;
	for(uint32_t x = 0; x < 1000000; x++){}
	RELAY_LAMP_OFF;
}

void GPIO_Config(void){
	RCC -> IOPENR |= RCC_IOPENR_GPIOAEN;					//GPIOA clock enable
	RCC -> IOPENR |= RCC_IOPENR_GPIOBEN;					//GPIOB clock enable

	GPIOA -> MODER &= ~(GPIO_MODER_MODE12_1);				//PA12 output push/pull -> GOOD LED
	GPIOA -> MODER &= ~(GPIO_MODER_MODE11_1);				//PA11 output push/pull	-> FAULT LED
	GPIOA -> MODER &= ~(GPIO_MODER_MODE0_Msk);				//PA0 input no pullup/pulldown -> PES photoelectric sensor
	GPIOA -> MODER &= ~(GPIO_MODER_MODE1_Msk);				//PA1 input no pullup/pulldown -> IS1 inductive sensor
	GPIOA -> MODER &= ~(GPIO_MODER_MODE2_Msk);				//PA2 input no pullup/pulldown -> IS2 inductive sensor
	GPIOA -> MODER &= ~(GPIO_MODER_MODE3_Msk);				//PA3 input no pullup/pulldown -> OPEN endstop
	GPIOA -> MODER &= ~(GPIO_MODER_MODE4_Msk);				//PA4 input no pullup/pulldown -> CLOSE endstop

	GPIOB -> MODER &= ~(GPIO_MODER_MODE0_1);				//PB0 output push/pull  -> OPTO 2
	GPIOB -> MODER &= ~(GPIO_MODER_MODE1_1);				//PB1 output push/pull	-> OPTO 1
	GPIOB -> MODER &= ~(GPIO_MODER_MODE2_1);				//PB2 output push/pull	-> OPTO 4
	GPIOB -> MODER &= ~(GPIO_MODER_MODE3_1);				//PB3 output push/pull	-> OPTO 3
	GPIOB -> MODER &= ~(GPIO_MODER_MODE4_1);				//PB4 output push/pull	-> OPTO 5
	GPIOB -> MODER &= ~(GPIO_MODER_MODE5_Msk);				//PB5 input no pullup/pulldown -> Receiver 1
	GPIOB -> MODER &= ~(GPIO_MODER_MODE6_Msk);				//PB6 input no pullup/pulldown -> Receiver 1
	GPIOB -> MODER &= ~(GPIO_MODER_MODE7_Msk);				//PB7 input no pullup/pulldown -> Receiver 1
	GPIOB -> MODER &= ~(GPIO_MODER_MODE8_Msk);				//PB8 input no pullup/pulldown -> Receiver 1
	GPIOB -> MODER &= ~(GPIO_MODER_MODE9_Msk);				//PB9 input no pullup/pulldown -> Receiver 1


}

void Relay_open_on(){
	RELAY_LAMP_ON;
	RELAY_LEFT1_ON;
	delay(relay_delay);
	RELAY_LEFT2_ON;
}

void Relay_open_off(){
	RELAY_LEFT2_OFF;
	delay(relay_delay);
	RELAY_LEFT1_OFF;
	RELAY_LAMP_OFF;
}

void Gate_open(){
	uint8_t x = 0;
	Relay_open_on();
	x = 1;
	while(x == 1){
		if(IS_fault_var) IS_FAULT();
		else if(OPEN_endstop || IS1){
			Relay_open_off();
			x = 0;
		}
		else if(RECEIVER2){
			Relay_open_off();
			delay(1000);
			x = 0;
			Gate_close();
		}
	}
}

void Relay_close_on(){
	RELAY_LAMP_ON;
	RELAY_RIGHT1_ON;
	delay(relay_delay);
	RELAY_RIGHT2_ON;
}

void Relay_close_off(){
	RELAY_RIGHT2_OFF;
	delay(relay_delay);
	RELAY_RIGHT1_OFF;
	RELAY_LAMP_OFF;
}

void Gate_close(){
	uint8_t x = 0;
	Relay_close_on();
	x = 1;
	while(x == 1){
		if(IS_fault_var) IS_FAULT();
		else if(CLOSE_endstop || IS2){
			Relay_close_off();
			x = 0;
		}
		else if(RECEIVER1){
			Relay_close_off();
			delay(1000);
			x = 0;
			Gate_open();
		}
	}
}

void Receivers_FAULT(){
	uint8_t x = 0;
	if(RECEIVER1 || RECEIVER2 || RECEIVER3 || RECEIVER4){
		LED_GOOD_OFF;
		RELAY_LAMP_OFF;
		RELAY_LEFT1_OFF;
		RELAY_LEFT2_OFF;
		RELAY_RIGHT1_OFF;
		RELAY_RIGHT2_OFF;
		if(IS_fault_var) IS_FAULT();
		x = 1;
	}
	while(x == 1){
		LED_FAULT_ON;
		delay(1000);
		LED_FAULT_OFF;
		delay(1000);
	}
}

void IS_FAULT(){
	if(IS_fault_var || IS1 || IS2){
		IS_fault_var = 1;
		LED_GOOD_OFF;
		RELAY_LAMP_OFF;
		RELAY_LEFT1_OFF;
		RELAY_LEFT2_OFF;
		RELAY_RIGHT1_OFF;
		RELAY_RIGHT2_OFF;
	}
	while(IS_fault_var || IS1 || IS2){
		LED_FAULT_ON;
		delay(300);
		LED_FAULT_OFF;
		delay(300);
	}
}

void SysTick_Handler(){
	ticks++;
}

void delay(uint32_t time_ms){
	uint32_t start_time = ticks;

	while(ticks < (start_time + time_ms));
}

void Interrupt_Config(){
	EXTI -> RTSR1 |= EXTI_RTSR1_RT1 | EXTI_RTSR1_RT2;		//Active on rising edge PA1 && PA2
	EXTI -> EXTICR[0] &= ~(EXTI_EXTICR1_EXTI1_0) & ~(EXTI_EXTICR1_EXTI2_0); 	//Set interupt pins as PA1 && PA2
	EXTI -> IMR1 |= EXTI_IMR1_IM1 | EXTI_IMR1_IM2;			//Clearing mask PA1 && PA2

	NVIC_SetPriority(EXTI0_1_IRQn, 1);						//Set interrupt Priority PA1
	NVIC_SetPriority(EXTI2_3_IRQn, 1);						//Set interrupt Priority PA2
	NVIC_EnableIRQ(EXTI0_1_IRQn);							//Enable interrupt PA1
	NVIC_EnableIRQ(EXTI2_3_IRQn);							//Enable interrupt PA2

}

void EXTI0_1_IRQHandler(void)
{
	for(volatile int i = 0; i < 10000; i++) __NOP();
	if(!(IS1)){
		EXTI->RPR1 |= EXTI_RPR1_RPIF1;
	}
	if(EXTI->RPR1 & EXTI_RPR1_RPIF1){
		EXTI->RPR1 |= EXTI_RPR1_RPIF1;
		IS_fault_var = 1;
	}
}

void EXTI2_3_IRQHandler(void)
{
	for(volatile int i = 0; i < 10000; i++) __NOP();
	if(!(IS2)){
		EXTI->RPR1 |= EXTI_RPR1_RPIF2;
	}
	else if(EXTI->RPR1 & EXTI_RPR1_RPIF2){
		EXTI->RPR1 |= EXTI_RPR1_RPIF2;
		IS_fault_var = 1;
	}
}
