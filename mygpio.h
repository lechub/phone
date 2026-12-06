/*
 * mygpio.h
 *
 *  Created on: 07.11.2016
 *      Author: lechu
 */

#ifndef MYGPIO_H_
#define MYGPIO_H_

#include "config.h"

typedef enum{
	NO_CHANGE, IS_SET, IS_CLEARED
}PinReading;



bool setupAllGpio();
void shutdownGpio();
bool getButtonState(unsigned char buttonNr);

bool getTarczaState();

bool getImpulsState();

bool getSrodekState();

bool getSluchawkaState();

void setLed1(bool newState);

void setLed2(bool newState);


/**
 * zwraca ostatnie zmiany w klawiszach
 * jesli nie bylo zadnych zmian (czyli buttonsChange[] zawiera same NO_CHANGE - zwraca false)
 */

bool getButtonsChange(PinReading buttonsChange[buttonsCount]);

PinReading getSluchawkaChange();

#endif /* MYGPIO_H_ */
