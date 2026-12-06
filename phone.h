/*
 * phone.h
 *
 *  Created on: 08.11.2016
 *      Author: lechu
 */

#ifndef PHONE_H_
#define PHONE_H_

#include "SplitPrg.h"
#include "Scenario.h"
#include <vector>

typedef enum{
	TEL_OFF, TEL_ACTIVE
}TelState;

//typedef vector<PinReading> ButtChanges;

CoroutineTask phoneLoop();


#endif /* PHONE_H_ */
