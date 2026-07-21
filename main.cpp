/*
 * OLED_Watch_2.cpp
 *
 * Created: 10/31/2017 2:29:59 PM
 * Author : orencollaco
 */ 

#include <avr/io.h>
#include "Essential.h"
//#include "BootLogo.h"
#include "TimeKeeper.h"
#include "WatchUI.h"
#define Display OLED_01

void Setup();

int main()
{
	Setup();
	UI.begin();
}

void Setup(){
	setPinDirection(0,5,1);
	setPinDirection(2,5,1);
	setPinDirection(1,3,1);
	setPinDirection(1,0,0);
	setPinDirection(1,1,0);
	setPinState(1,0,1);
	setPinState(1,1,1);
	setPinState(0,5,1);
	setPinState(2,5,1);
	sei();
	USART_Init(25);
	Notify(PSTR("Hello, Mega328P alive."));
	I2C_Init(1,0);
	//Init_CTC_T1(1, TIMER1_COUNT_1MS);
	FLASH = 1;
	_delay_ms(5);
	FLASH = 0;
	enableI2CPower(0);
	CHARGE_EN = 0;
	_delay_ms(200);
	enableI2CPower(1);
	CHARGE_EN = 1;
	
}

