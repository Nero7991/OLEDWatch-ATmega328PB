/*
 * ProjectDef.h
 *
 * Created: 10/31/2017 4:23:06 PM
 *  Author: orencollaco
 */ 


#ifndef PROJECTDEF_H_
#define PROJECTDEF_H_

#define CHRG					GET_BITFIELD(PINC).bit0
#define STDBY					GET_BITFIELD(PINC).bit1
#define FLASH					GET_BITFIELD(PORTC).bit3
#define I2C_POWER_EN			GET_BITFIELD(PORTD).bit5
#define CHARGE_EN				GET_BITFIELD(PORTB).bit5
#define INDICATE_LED			GET_BITFIELD(PORTC).bit3

#define NO_MILLIS
#define I2C_POWER_CONTROLLABLE

//DEBUG
//#define STATS
//#define DEBUG_UI
//#define DEBUG_SWITCH
//#define DEBUG_TIMER
//#define DEBUG_BATT
#define EXT_OSC

#define NO_VOLTAGE_DIVIDER

typedef void (*Fptr)(uint8_t);

typedef struct bitstruct
{
	unsigned char bit0 : 1;
	unsigned char bit1 : 1;
	unsigned char bit2 : 1;
	unsigned char bit3 : 1;
	unsigned char bit4 : 1;
	unsigned char bit5 : 1;
	unsigned char bit6 : 1;
	unsigned char bit7 : 1;
}bit_field;
#define GET_BITFIELD(addr)( *((volatile bit_field*)&(addr))  )

//Voltage divider parameters and calibration value
#define VREF							1.100L
#define R1								1000.0
#define	R2								6800.0
#define CALI							0.9824L

//USART Baud rate
#define F_CPU 8000000
#define BAUD 38400
#define MYUBRR F_CPU/16/BAUD-1



#endif /* PROJECTDEF_H_ */