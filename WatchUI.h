/*
 * WatchUI.h
 *
 * Created: 11/3/2017 1:05:16 PM
 *  Author: orencollaco
 */ 


#ifndef WATCHUI_H_
#define WATCHUI_H_
#include "OLED_01.h"
#include "BootLogo.h"
#include "TimeKeeper.h"
#include "Timer.h"
#include "Switch.h"
#include "Batt.h"

#define WATCH_MODE_NORMAL		00
#define WATCH_MODE_SET			01	
#define WATCH_MODE_CDOWN		02
//#define WATCH_MODE_CDOWNSET		03	

#define FLASH_MODE_CONTINUOUS		0
#define FLASH_MODE_BLINK			1
#define FLASH_MODE_MAX				1

#define EDIT_PTR_HOUR		0
#define EDIT_PTR_MINUTE		1
#define EDIT_PTR_SECOND		2
#define EDIT_PTR_AM			3
#define EDIT_PTR_WDAY		4
#define EDIT_PTR_DAY		5
#define EDIT_PTR_MONTH		6

#define MODE_SET_DEC		3
#define MODE_SET_RIGHT		0
#define MODE_SET_INC		2
#define MODE_SET_LEFT		1
#define MODE_NORMAL_FLASH	3

#define DOUBLEPRESS_INC		5


class WatchUI{
	
	public:
	
		static TimeKeeper T;
		
		static OLED_01 Disp;
		
		static StringN *Str;
		
		static SwitchClass S1, S2, S3, S4;
		
		static bool IsCharging, IsNewYear, FlashEnabled, PreventSleep, ShowBatt, SkipBattUpdate, IsFirstTime, BrightnessSet, ExternalPower, Second, UpdateFace, RunBootSeq, DispON; 
		
		static uint16_t BattVoltage;
		
		static TimerClass T1, T2, T3, T4;
		
		static Batt B;
		
		static uint8_t WatchMode, FlashMode, DispBrightness, editPointer, OldMinute, CurrentMinute, SecondPtr;
	
		static void begin();
		
		static void initializeDisplay();
		
		static void runBootSequence();
		
		static void updateTimeKeeper();
		
		static void clearFlag();
		
		static void resetToNormal(uint8_t timer_ID);
		
		static void adjustClockValue(uint8_t switch_ID);
		
		static void adjustDispBrightness(uint8_t switch_ID);
		
		static void updateWatchUI();
		
		static void updateWatchFace();
		
		static void updateSeconds();
		
		static void modulateFlash(uint8_t timer_ID);
		
		static void secondPassedUI(uint8_t timer_ID);
		
		static void switchShortPressed(uint8_t switch_ID);
		
		static void switchLongPressed(uint8_t switch_ID);
		
		static void switchDoublePressed(uint8_t switch_ID);
		
		static void switchContinuousPressed(uint8_t switch_ID);
	
};

extern WatchUI UI;

#endif /* WATCHUI_H_ */