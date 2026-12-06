/*
 * wiringPi_dummy.cpp
 *
 *  Created on: 10.11.2016
 *      Author: lechu
 */

#include "wiringPi.h"
#include "config.h"

int  wiringPiSetup       (void){ LOG("wiringPiSetup"); return 0; }

int  wiringPiSetupSys    (void){LOG("wiringPiSetupSys"); return 0; }
int  wiringPiSetupGpio   (void){LOG("wiringPiSetupGpio"); return 0; }
int  wiringPiSetupPhys   (void){LOG("wiringPiSetupPhys"); return 0; }

void pinModeAlt          (int pin, int mode) {	; }
void pinMode             (int pin, int mode){	 }
void pullUpDnControl     (int pin, int pud){	 }
int  digitalRead         (int pin){	 return 0; }
void digitalWrite        (int pin, int value){	 }
void pwmWrite            (int pin, int value){	 }
int  analogRead          (int pin){	 return 0;}
void analogWrite         (int pin, int value){	 }


int  piBoardRev          (void) { return 0;	 }
void piBoardId           (int *model, int *rev, int *mem, int *maker, int *overVolted) {	 }
int  wpiPinToGpio        (int wpiPin) { return 0;	}
int  physPinToGpio       (int physPin) { return 0;	}
void setPadDrive         (int group, int value) { }
int  getAlt              (int pin) { return 0; }
void pwmToneWrite        (int pin, int freq) {	 }
void digitalWriteByte    (int value){	 }
unsigned int  digitalReadByte     (void){ return 0; }
void pwmSetMode          (int mode) {	}
void pwmSetRange         (unsigned int range) {	 }
void pwmSetClock         (int divisor){ }
void gpioClockSet        (int pin, int freq){ }
