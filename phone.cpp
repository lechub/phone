/*
 * phone.cpp
 *
 *  Created on: 07.11.2016
 *      Author: lechu
 */

#include <thread>
#include <chrono>
#include <string>

#include "phone.h"
#include "config.h"
#include "mygpio.h"
#include "SplitPrg.h"
//#include <unistd.h>
#include "Scenario.h"

const std::chrono::milliseconds TIME_SLICE_FOR_MAIN_MS {300};// 300ms;

Scenario * activeScenario = nullptr;

TelState telState = TelState::TEL_OFF;


void toStateOff(){
	telState =  TelState::TEL_OFF;
	setLed1(false);
	if (activeScenario) activeScenario->stopPlaying();
}

void toStateActive(Scenario * scen){
	if (activeScenario){
		activeScenario->stopPlaying();
		telState =  TelState::TEL_ACTIVE;
		setLed1(true);
	}
}


vector<char> wybrane;



Scenario * checkScenario(){
	for (Scenario * scen :scenarios){
		Cyfry wzor = scen->getCyfry();
		unsigned int ilosc = wzor.size();
		if (ilosc < 1) return nullptr;
		if (wybrane.size() < ilosc) return nullptr;
		int offset = wybrane.size() - ilosc;
		bool porownanie = true;
		for (unsigned int j = 0; j < ilosc; j++){
			if ((wzor)[j] != wybrane[j+offset]){
				porownanie = false;
				break;
			}
		}
		LOGIF(porownanie,"Cyfry pasuja w scenariuszu: " + scen->getName());
		if (porownanie) return scen;
	}
	return nullptr;
}


void dodajNumer(char numer){
	//unsigned int size = wzor->size();
	while (wybrane.size() >= MAX_ILOSC_CYFR){
		wybrane.erase(wybrane.begin());
	}
	wybrane.push_back(numer);
	LOG("nowy numer:" + numer);
}

std::string getNumbers(){
	std::string result(wybrane.begin(),wybrane.end());
	return result;
//	for( char znak : wybrane){
//		wybrane.
//	}
}

void czyscNumery(){
	wybrane.clear();
}

//bool cyfryZgodne = false;

//ButtChanges buttChanges(10);

char getPushed(){
	PinReading buttonChanges[buttonsCount];
	if (getButtonsChange( buttonChanges)){
		for (int i = 0; i<buttonsCount; i++ ){
			if (buttonChanges[i] == PinReading::IS_SET){
				return i+1;
			}
		}
	}
	return 0;
}


bool playingAllowed = false;

unsigned char byteBuffer;

void phoneLoop(){
	LOG("phoneLoop() start");
	toStateOff();
	LOG("state: OFF");
	while(true){
		std::this_thread::sleep_for(TIME_SLICE_FOR_MAIN_MS);
		//usleep(300*1000);
		while (pipeRead(&byteBuffer, 1) > 0){
			LOG("wykrecony: " + (wchar_t)byteBuffer);// LOG(byteBuffer);
			dodajNumer((char)byteBuffer);
			LOG(getNumbers());
			Scenario * nowyScen = checkScenario();
			if (nowyScen){
				czyscNumery();
				getPushed();    // pominiecie zmian przyciskow dla nowego scenariusza
				if(activeScenario == nowyScen){ // wylaczenie trwajacego scenariusza
					activeScenario = nullptr;
					toStateOff();
				}else{
					activeScenario = nowyScen;      // wlaczenie innego scenariusza
					toStateActive(activeScenario);
					LOG("nowy scenariusz..");
				}
			}
		}
		// scenariusz ustalony
		if (! activeScenario) continue;         // jesli nieaktywny zaden to poczekac na aktywacje

		PinReading sluchawka = getSluchawkaChange();
		if(sluchawka == PinReading::IS_CLEARED){
			playingAllowed = true;
			LOG("playing allowed");
		}else if (sluchawka == PinReading::IS_SET){
			playingAllowed = false;
			LOG("playing denied");
			activeScenario->stopPlaying();
		}
		if (playingAllowed){
			char pushed = getPushed();
			if (pushed > 0){
				LOG("nacisnieto" + std::to_string(pushed) );
				activeScenario->startPlaying(pushed);
			}
		}
	}

}
