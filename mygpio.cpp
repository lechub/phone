/*
 * mygpio.cpp
 *
 *  Created on: 07.11.2016
 *      Author: lechu
 */

//#include <wiringPi.h>
#include "wiringPi.h"

#include "mygpio.h"
#include "wiringPi.h"

//const int pinsButton [buttonsCount] = {1,2,3,4,5,6,7,8,9,10};
//const int pinsButtGpioNr[buttonsCount]= {21, 20, 26, 16, 19, 13, 27, 18, 17, 15,};
//
//const int pinSrodek = 22;
//const int pinSluchawka = 14;
//
//const int pinImpuls = 23;
//const int pinTarcza = 4;
//
//const int pinLed1 = 6;
//const int pinLed2 = 5;



/*
pinsIn = {
                 '1': 21, '2': 20, '3': 26, '4': 16, '5': 19,
                            '6': 13, '7': 27, '8': 18, '9': 17, '10': 15,
            'srodek': 22, 'sluchawka': 14,
            'impuls' : 23, 'tarcza' : 4
            }
pinLed1 = 6
pinLed2 = 5
 */


void setGpioAsInputHi(int nrWe){
	pinMode(nrWe, INPUT);
	pullUpDnControl(nrWe, PUD_UP);
}

void setGpioAsOutput(int nrWe){
	pinMode(nrWe, OUTPUT);
	pullUpDnControl(nrWe, PUD_OFF);
	digitalWrite(nrWe, LOW);
}

bool setupAllGpio(){

	wiringPiSetupGpio();
	//      wiringPiSetupSys();
	for (unsigned int i = 0; i< buttonsCount; i++){
		setGpioAsInputHi(pinsButtGpioNr[i]);
	}
	setGpioAsInputHi(pinSrodek);
	setGpioAsInputHi(pinSluchawka);
	setGpioAsInputHi(pinImpuls);
	setGpioAsInputHi(pinTarcza);
	setGpioAsOutput(pinLed1);
	setGpioAsOutput(pinLed2);
	return true;
}

/**
 * Zwraca aktualny stan pinu przycisku 1..10 - true gdy stan wysoki i false gdy niski
 */
bool getButtonState(unsigned char buttonNr){
	if (buttonNr < 1) return false;
	unsigned char nr = buttonNr-1;
	if (nr >= buttonsCount) return false;
	return (digitalRead(pinsButtGpioNr[nr]) == HIGH);
}

bool getTarczaState(){
	return (digitalRead(pinTarcza) == HIGH);
}

bool getImpulsState(){
	return (digitalRead(pinImpuls) == HIGH);
}

bool getSrodekState(){
	return (digitalRead(pinSrodek) == HIGH);
}

bool getSluchawkaState(){
	return (digitalRead(pinSluchawka) == HIGH);
}

void setLed1(bool newState){
	digitalWrite(pinLed1, newState ? HIGH : LOW);
}

void setLed2(bool newState){
	digitalWrite(pinLed2, newState ? HIGH : LOW);
}

bool lastButtonsState[buttonsCount];
/**
 * zwraca ostatnie zmiany w klawiszach
 * jesli nie bylo zadnych zmian (czyli buttonsChange[] zawiera same NO_CHANGE - zwraca false)
 */

bool getButtonsChange(PinReading buttonsChange[buttonsCount]){
	bool result = false;
	for (int i = 0; i < buttonsCount; i++ ){
		bool butt = !getButtonState(i+1);// bo nacisniety to ustawiony
		if (lastButtonsState[i] == butt){
			buttonsChange[i] = PinReading::NO_CHANGE;
			continue;
		}else{
			lastButtonsState[i] = butt;
			buttonsChange[i] = (butt ? PinReading::IS_SET : PinReading::IS_CLEARED);
			result = true;
		}
	}
	return result;
}

PinReading getSluchawkaChange(){
	static bool sluchawkaState;
	if (getSluchawkaState() == sluchawkaState){
		return PinReading::NO_CHANGE;
	}
	sluchawkaState = !sluchawkaState;
	return sluchawkaState ? PinReading::IS_SET : PinReading::IS_CLEARED;
}


