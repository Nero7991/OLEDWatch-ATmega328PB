/*
 * WatchUI.cpp
 *
 * Created: 11/3/2017 1:04:50 PM
 *  Author: orencollaco
 */ 

#include "WatchUI.h"

WatchUI UI;


StringN* WatchUI::Str;
TimeKeeper WatchUI::T;
OLED_01 WatchUI::Disp;
SwitchClass WatchUI::S1;
SwitchClass WatchUI::S2;
SwitchClass WatchUI::S3;
SwitchClass WatchUI::S4;
TimerClass WatchUI::T1;
TimerClass WatchUI::T2;
TimerClass WatchUI::T3;
TimerClass WatchUI::T4;
Batt WatchUI::B;
bool WatchUI::IsNewYear;
bool WatchUI::IsCharging;	bool WatchUI::DispON;
bool WatchUI::FlashEnabled = 0;	bool WatchUI::RunBootSeq = 0;
bool WatchUI::PreventSleep = 0; bool WatchUI::UpdateFace = 0;
bool WatchUI::ShowBatt = 0;	bool WatchUI::Second = 0;
bool WatchUI::SkipBattUpdate = 0; bool WatchUI::ExternalPower = 0;
bool WatchUI::IsFirstTime = 1;	bool WatchUI::BrightnessSet = 0; 

uint8_t WatchUI::WatchMode; uint8_t WatchUI::editPointer; uint8_t WatchUI::DispBrightness;
uint8_t WatchUI::OldMinute; uint8_t WatchUI::CurrentMinute; uint8_t WatchUI::SecondPtr;
uint16_t WatchUI::BattVoltage = 0; uint8_t WatchUI::FlashMode = 0;


void WatchUI::begin(){
	B.setParam(3700,4500,3300,0x0E);
	B.initialize();
	Notify(PSTR("Initializing UI..."));
	Notify(PSTR("Initializing Internal Timers..."));
	Timer.begin();
	T1.initializeTimer();
	T2.initializeTimer();
	T3.initializeTimer();
	T4.initializeTimer();
	Notify(PSTR("Done."));
	Notify(PSTR("Initializing Switches..."));
	Switch.begin();
	S1.initializeSwitch(2,6, &S1);
	S2.initializeSwitch(2,7, &S2);
	S3.initializeSwitch(0,1, &S3);
	S4.initializeSwitch(0,0, &S4);
	S1.shortPress(switchShortPressed);
	S1.longPress(switchLongPressed);
	S1.continuousLongPress(switchContinuousPressed);
	//S1.doublePress(switchDoublePressed);
	Switch.enableSamePtrMode(true);
	Notify(PSTR("Done."));
	initializeDisplay();
	runBootSequence();
	Notify(PSTR("Initializing RTC..."));
	T.setTime(11,59,50);		//11,59,50
	T.setDate(7,31,12,2017);     //4,2,11,2017
	T.setAM(0);
	Init_CTC_T2_ExtOsc(2,31);                //7,31
	OldMinute = T.getMinutes();
	Notify(PSTR("Done."));
	Notify(PSTR("UI Initialization Successful."));
	#ifndef DEBUG_UI
	Notify(PSTR("UART will be disabled after USB is disconnected."));
	//USART_Enable(0);
	#endif
	sei();
	while(1){
		if(FlashEnabled == 1 || WatchMode == WATCH_MODE_SET)
		allowSleep(0);
		//if(!FlashEnabled && WatchMode == WATCH_MODE_NORMAL)
		//allowSleep(1);
		if(sleepAllowed() && !UpdateFace && !Second && !RunBootSeq){	
			enableADC(false);
			set_sleep_mode(SLEEP_MODE_PWR_SAVE);
			sleep_enable();
			sei();
			getReadyToSleep();
			#ifdef DEBUG_UI
			printStringCRNL("Sleeping...");
			#endif
			//FLASH = 0;
			sleep_mode();
		}
		if(Second){
			PRR = 0;
			enableADC(1);
			UI.secondPassedUI(0);
			Second = 0;
			//printStringCRNL("Status:");
			//printNumber(Disp.readStatus());
		}
		if(UpdateFace){
			updateWatchFace();
			UpdateFace = 0;
		}
		if(RunBootSeq){
			initializeDisplay();
			runBootSequence();
			RunBootSeq = 0;
		}
	}
}

void WatchUI::initializeDisplay(){
		Notify(PSTR("Initializing OLED Display..."));
		enableI2C(0);
		enableI2CPower(0);
		_delay_ms(400);
		enableI2CPower(1);
		enableI2C(1);
		I2C_Init(0,0);
		_delay_ms(10);
		I2C_Init(1,0);
		_delay_ms(400);
		WatchMode = WATCH_MODE_NORMAL;
		Str = &Disp;
		Disp.setDeviceAddress(0x3C);
		Disp.setAddressingMode(PAGE_ADDRESSING);
		_delay_ms(100);
		Disp.initialize();
		Disp.enablePower(0);
		DispBrightness = 100;
		Disp.setContrastTo(DispBrightness);
		Disp.clearDisplay();
		Notify(PSTR("Done"));
		
}

void WatchUI::runBootSequence(){
		Notify(PSTR("Running Boot Sequence..."));
		Disp.displayFrame(OLED_BootLogo);
		Disp.enablePower(1);
		_delay_ms(1000);
		Disp.clearDisplay();
		Disp.setFontSize(2);
		Disp.goToLine(3);
		Disp.setColumnStart(10);
		Str->printString("OLED Watch");
		_delay_ms(1000);
		Disp.clearDisplay();
		Notify(PSTR("Done"));
		DispON = 1;
}

void WatchUI::updateWatchUI(){
	
}

void WatchUI::resetToNormal(uint8_t timer_ID){
	if(timer_ID == 0){
		allowSleep(1);
		T1.resetCallbackTimer();
		WatchMode = WATCH_MODE_NORMAL;
	}
	if(timer_ID == 1){
		allowSleep(1);
		T2.resetCallbackTimer();
		T4.resetCallbackTimer();
		FlashEnabled = 0;
		FLASH = 0;
	}
	if(timer_ID == 2){
		BrightnessSet = 0;
		allowSleep(1);
	}
	UpdateFace = 1;
}

void WatchUI::modulateFlash(uint8_t timer_ID){
		static uint8_t C1;
		if(!FlashEnabled){
			T4.resetCallbackTimer();
			FLASH = 0;
			allowSleep(1);
		}
		if(timer_ID == 3){
			if(!C1 || C1 == 2){
				FLASH = 1;
				T4.setCallBackTime(30, 0, modulateFlash);
			}
			if(C1 == 1 || C1 == 3){
				FLASH = 0;
				C1 = 0;
				T4.setCallBackTime(180, 0, modulateFlash);
				return;
			}
			C1 += 1;
		}
		
}

void WatchUI::adjustClockValue(uint8_t switch_ID){
		T1.setCallBackTime(30000, 0, resetToNormal);
		PreventSleep = 1;
		switch(editPointer){
			case EDIT_PTR_WDAY:
			if(switch_ID == MODE_SET_DEC)
			T.setDate(T.getDayofWeekInNumber() - 1, T.getDay(), T.getMonth(), T.getYear());
			if(switch_ID == MODE_SET_INC)
			T.setDate(T.getDayofWeekInNumber() + 1, T.getDay(), T.getMonth(), T.getYear());
			break;
			case EDIT_PTR_HOUR:
			if(switch_ID == MODE_SET_DEC)
			T.setTime(T.getHours() - 1, T.getMinutes(), T.getSeconds());
			if(switch_ID == MODE_SET_INC)
			T.setTime(T.getHours() + 1, T.getMinutes(), T.getSeconds());
			break;
			case EDIT_PTR_MINUTE:
			if(switch_ID == MODE_SET_DEC)
			T.setTime(T.getHours(), T.getMinutes() - 1, T.getSeconds());
			if(switch_ID == MODE_SET_INC)
			T.setTime(T.getHours(), T.getMinutes() + 1, T.getSeconds());
			break;
			case EDIT_PTR_SECOND:
			if(switch_ID == MODE_SET_DEC)
			T.setTime(T.getHours(), T.getMinutes(), T.getSeconds() - 1);
			if(switch_ID == MODE_SET_INC)
			T.setTime(T.getHours(), T.getMinutes(), T.getSeconds() + 1);
			break;
			case EDIT_PTR_AM:
			if(switch_ID == MODE_SET_DEC)
			T.setAM(T.getAM() ^ 1);
			if(switch_ID == MODE_SET_INC)
			T.setAM(T.getAM() ^ 1);
			break;
			case EDIT_PTR_DAY:
			if(switch_ID == MODE_SET_DEC)
			T.setDate(T.getDayofWeekInNumber(), T.getDay() - 1, T.getMonth(), T.getYear());
			if(switch_ID == MODE_SET_INC)
			T.setDate(T.getDayofWeekInNumber(), T.getDay() + 1, T.getMonth(), T.getYear());
			break;
			case EDIT_PTR_MONTH:
			if(switch_ID == MODE_SET_DEC)
			T.setDate(T.getDayofWeekInNumber(), T.getDay(), T.getMonth() - 1, T.getYear());
			if(switch_ID == MODE_SET_INC)
			T.setDate(T.getDayofWeekInNumber(), T.getDay(), T.getMonth() + 1, T.getYear());
			break;
			/*case 7:
			if(switch_ID == MODE_SET_DEC)
			T.setDate(T.getDayofWeekInNumber(), T.getDay(), T.getMonth(), T.getYear() - 1);
			if(switch_ID == MODE_SET_INC)
			T.setDate(T.getDayofWeekInNumber(), T.getDay(), T.getMonth(), T.getYear() + 1);
			break;*/
		}
}

void WatchUI::switchLongPressed(uint8_t switch_ID){
	#ifdef DEBUG_UI
	Notify(PSTR("Long Pressed Routine Called by: "));
	printNumber(switch_ID);
	#endif
	switch(switch_ID){
		case MODE_SET_LEFT:
		WatchMode ^= WATCH_MODE_SET;
		if(WatchMode == WATCH_MODE_SET){
			T1.setCallBackTime(30000, 0, resetToNormal);
			allowSleep(0);
		}
		UpdateFace = 1;
		break;
		case MODE_SET_RIGHT:
			resetIn(0);
			enableI2CPower(0);
			_delay_ms(2);
			enableI2CPower(1);
			I2C_Init(0,0);
			I2C_Init(1,0);
			RunBootSeq = 1;
		break;
		case MODE_SET_INC:
		if(WatchMode == WATCH_MODE_NORMAL){
			FlashEnabled = 1;
			if(FlashMode == FLASH_MODE_MAX)
			FlashMode = FLASH_MODE_BLINK;
			else
			FlashMode += 1;
			T2.setCallBackTime(60000, 0, resetToNormal);
			T4.setCallBackTime(10, 0, modulateFlash);
			allowSleep(0);
		}
		break;
		case MODE_SET_DEC:
		if(WatchMode == WATCH_MODE_NORMAL){
			DispON = 1;
			UpdateFace = 1;
		}
	}
}

void WatchUI::switchContinuousPressed(uint8_t switch_ID){
	#ifdef DEBUG_UI
	Notify(PSTR("Continuous Pressed Routine Called by: "));
	printNumber(switch_ID);
	#endif
	if(WatchMode == WATCH_MODE_SET){
		adjustClockValue(switch_ID);
	}
	UpdateFace = 1;
}

void WatchUI::switchShortPressed(uint8_t switch_ID){
	#ifdef DEBUG_UI
	Notify(PSTR("Short Pressed Routine Called by: "));
	printNumber(switch_ID);
	#endif
	if(WatchMode == WATCH_MODE_SET){
		adjustClockValue(switch_ID);
		if(switch_ID == MODE_SET_LEFT){
			if(!editPointer)
			editPointer = 6;
			else
			editPointer -= 1;
		}
		if(switch_ID == MODE_SET_RIGHT){
			if(editPointer <= 6)
			editPointer += 1;
			if(editPointer == 7)
			editPointer = 0;
		}
	}
	if(WatchMode == WATCH_MODE_NORMAL){
		switch(switch_ID){
			case MODE_SET_INC:
			FlashEnabled ^= 1;
			if(FlashEnabled){
				FLASH = 1;
				T2.setCallBackTime(60000, 0, resetToNormal);
				allowSleep(0);
			}
			else{
				FLASH = 0;
				T2.resetCallbackTimer();	
				T4.resetCallbackTimer();
			}
			break;	
		}
		adjustDispBrightness(switch_ID);
	}
	UpdateFace = 1;
}

void WatchUI::switchDoublePressed(uint8_t switch_ID){
	#ifdef DEBUG_UI
	Notify(PSTR("Double Pressed Routine Called by: "));
	printNumber(switch_ID);
	#endif
	UpdateFace = 1;
}

void WatchUI::secondPassedUI(uint8_t timer_ID){
	if(!IsFirstTime){
		if(T.getSeconds() % 10 != 0 && WatchMode == WATCH_MODE_NORMAL){
			updateSeconds();
		}
	}
	if(IsFirstTime || T.getSeconds() % 10 == 0 || WatchMode == WATCH_MODE_SET || ExternalPower){
		if(T.getSeconds() == 0 && T.getMinutes() == 0 && T.getHours() == 1 && T.getAM())
		DispON = 0;
		if(T.getSeconds() == 0 && T.getMinutes() == 0 && T.getHours() == 5 && T.getAM())
		DispON = 1;
		if(!SkipBattUpdate)
			B.updateBatt();
		if(isI2CInitialized())
		updateWatchFace();
		else
		initializeDisplay();
		CHARGE_EN = 1;
	}
	if(ExternalPower){
		if(T.getSeconds() % 10 == 8)
		//CHARGE_EN = 0;
		if(T.getSeconds() % 10 == 9){
			B.updateBatt();
			CHARGE_EN = 1;
		}
	}
	if(!CHRG || !STDBY)
	USART_Enable(1);
	if(CHRG && STDBY)
	USART_Enable(0);
	if(T.getSeconds() % 10 != 8 || 1){
		if(!CHRG || !STDBY)
		ExternalPower = 1;
		if(CHRG && STDBY)
		ExternalPower = 0;
	}
	IsFirstTime = 0;
}

void WatchUI::adjustDispBrightness(uint8_t switch_ID){
	switch(switch_ID){
		case MODE_SET_RIGHT:
		if(DispON)
		if(DispBrightness < 240)
			DispBrightness += 50;
		DispON = 1;
		BrightnessSet = 1;
		T3.setCallBackTime(1000, 0, resetToNormal);
		allowSleep(0);
		break;
		case MODE_SET_LEFT:
		if(DispBrightness)
			DispBrightness -= 50;
		else
			DispON = 0;
		BrightnessSet = 1;
		T3.setCallBackTime(1000, 0, resetToNormal);
		allowSleep(0);
		break;
	}
	UpdateFace = 1;
}

void WatchUI::updateWatchFace(){
	//return;
	static bool toggleUpperText = 0;
	//First Line of Display
	//Displays the day of week
	Disp.enablePower(DispON);
	Disp.setContrastTo(DispBrightness);
	CurrentMinute = T.getMinutes();
	SkipBattUpdate = 0;
	if(!WatchMode){
		if(OldMinute != CurrentMinute){
			SkipBattUpdate = 1;
			if(!FlashEnabled){
				FLASH = 1;
				FlashEnabled = 1;
				T2.setCallBackTime(3, 0, resetToNormal);
				allowSleep(0);
			}
		}
	}
	OldMinute = CurrentMinute;
	if(T.getMonth() == 1 && T.getDay() == 1){
		IsNewYear = 0;
	}
	else
	{ 
		IsNewYear = 0;
	}
	Disp.setFontSize(2); 
	if(!IsNewYear){
		Disp.goToLine(0);
		Disp.setColumnStart(10);
		if(B.getVoltage() - 3200L >= 0){
			Str->printNumber(((B.getVoltage() - 3200L)/10));
		}
		else
		Str->printString("0");
		if(!CHRG)
		Str->printChar('C');
		if(!STDBY)
		Str->printChar('F');
		if(CHRG && STDBY)
		Str->printChar('%');
		if(BrightnessSet){
			Str->printChar(' ');
			Str->printChar('B');
			Disp.goToColumn(Disp.getColumn() + 2);
			Str->printNumber(DispBrightness/50);
		}
		Disp.clearLineAhead();
	} 
	else{
		if(toggleUpperText){
			Disp.goToLine(0);
			Disp.setColumnStart(10);
			Str->printString(T.getDayOfWeek());
			Disp.clearLineAhead();
			toggleUpperText = 0;
		}
		else{
			Disp.goToLine(0);
			Disp.setColumnStart(5);
			Str->printString("Batt = ");
			Str->printNumberWithPoint(B.getVoltage(),3);
			Disp.clearLineAhead();
			toggleUpperText = 1;
		}
	}
	Disp.goToLine(2);
	Disp.setColumnStart(1);
	if(WatchMode == WATCH_MODE_SET && editPointer == EDIT_PTR_HOUR)
	Disp.enableInvertMode(1);
	Disp.setFontSize(4);
	if(T.getHours() < 10)
	Str->printChar('0');
	Str->printNumber(T.getHours());
	Disp.enableInvertMode(0);
	Str->printChar(':');
	if(WatchMode == WATCH_MODE_SET && editPointer == EDIT_PTR_MINUTE)
	Disp.enableInvertMode(1);
	if(T.getMinutes() < 10)
	Str->printChar('0');
	Str->printNumber(T.getMinutes());
	Disp.enableInvertMode(0);  
	Str->printChar(':');
	SecondPtr = Disp.getColumn();
	if(WatchMode == WATCH_MODE_SET && editPointer == EDIT_PTR_SECOND)
	Disp.enableInvertMode(1);
	if(T.getSeconds() < 10)
	Str->printChar('0');
	Str->printNumber(T.getSeconds());
	Disp.enableInvertMode(0);
	
	
	if(WatchMode == WATCH_MODE_SET && editPointer == EDIT_PTR_AM)
	Disp.enableInvertMode(1);
	Disp.setFontSize(2);
	Disp.goToLine(3);
	if(T.getAM())
	Str->printString("A");
	else
	Str->printString("P");
	Disp.enableInvertMode(0);
	Disp.clearLineAhead();
	
	
	Disp.goToLine(6);
	Disp.setColumnStart(16);
	if(WatchMode == WATCH_MODE_SET && editPointer == EDIT_PTR_WDAY)
	Disp.enableInvertMode(1);
	Str->printString(T.getDayOfWeek());
	Disp.enableInvertMode(0);
	
	Disp.goToColumn(Disp.getColumn() + 6);
	if(WatchMode == WATCH_MODE_SET && editPointer == EDIT_PTR_DAY)
	Disp.enableInvertMode(1);
	if(T.getDay() < 10)
	Str->printChar('0');
	Str->printNumber(T.getDay());
	Disp.enableInvertMode(0);
	
	Disp.goToColumn(Disp.getColumn() + 6);
	if(WatchMode == WATCH_MODE_SET && editPointer == EDIT_PTR_MONTH)
	Disp.enableInvertMode(1);
	Str->printString(T.getMonthString());
	Disp.goToColumn(Disp.getColumn() + 2);
	
	//if(T.getMonth() < 10)
	//Str->printChar('0');
	//Str->printNumber(T.getMonth());
	Disp.enableInvertMode(0);
	Disp.clearLineAhead();
}

void WatchUI::updateSeconds(){
	Disp.setFontSize(4);
	Disp.goToLine(2);
	Disp.setColumnStart(SecondPtr);
	if(WatchMode == WATCH_MODE_SET && editPointer == 3)
	Disp.enableInvertMode(1);
	if(T.getSeconds() < 10)
	Str->printChar('0');
	Str->printNumber(T.getSeconds());
	Disp.enableInvertMode(0);
	if(WatchMode == WATCH_MODE_SET && editPointer == 4)
	Disp.enableInvertMode(1);
	Disp.setFontSize(2);
	Disp.goToLine(3);
	if(T.getAM())
	Str->printString("A");
	else
	Str->printString("P");
	Disp.enableInvertMode(0);
	Disp.clearLineAhead();
}

void WatchUI::updateTimeKeeper(){
	T.secondPassed();
}

ISR(TIMER2_COMPA_vect){
	#ifdef DEBUG_UI
	//printStringCRNL("Second");
	#endif
	UI.Second = 1;
	UI.updateTimeKeeper();
}

