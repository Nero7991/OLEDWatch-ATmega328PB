/*
 * DownTimeKeeper.h
 *
 * Created: 2/9/2018 8:53:18 PM
 *  Author: orencollaco
 */ 


#ifndef DOWNTIMEKEEPER_H_
#define DOWNTIMEKEEPER_H_

class DownTimeKeeper{
	private:
	
	uint8_t Hours, Minutes, Seconds, Day, miniSeconds;
	
	public:
	
	void miniSecondPassed();
	
	void secondPassed();
	
	void setTime(uint8_t hour, uint8_t minutes, uint8_t seconds);
	
	void setDays(uint8_t day);
	
	void memberChanged();
	
	uint8_t getMiniSecond();
	
	uint8_t getHours();
	
	uint8_t getMinutes();
	
	uint8_t getSeconds();
	
	uint8_t getDay();
	
	
};




#endif /* DOWNTIMEKEEPER_H_ */