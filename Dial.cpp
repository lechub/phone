/*
 * Dial.cpp
 *
 *  Created on: 07.11.2016
 *      Author: lechu
 */


//#include <sys/time.h>
#include <unistd.h>
#include <time.h>
#include <chrono>
#include <ctime>
#include <iostream>
#include <thread>
#include <string>


#include "mygpio.h"
#include "SplitPrg.h"
#include "config.h"

//using namespace std;

//const long sleepTimeUs = 7000;  //  mikrosekundy = 7milisekund?
const std::chrono::milliseconds TIME_SLICE_FOR_DIAL_MS {7};// 300ms;
const std::chrono::milliseconds TarczaDelayMaxMs {100};

void dialLoop(){
	LOG("dialLoop() start");
	bool terminateThread = false;

	using Clock = std::chrono::high_resolution_clock;
	using TimePoint = std::chrono::time_point<Clock>;
	TimePoint tarczaTimeStamp;
	TimePoint timeNow;
	bool tarcza = !getTarczaState();        // niski stan to zadzialanie
	bool impuls = !getImpulsState();        // j.w.
	unsigned char impulsy1 = 0;
	bool imp2 = !getImpulsState();
	bool imp1 = imp2;
	bool lastImpulsState = !getImpulsState();
	while(!terminateThread){
		std::this_thread::sleep_for(TIME_SLICE_FOR_DIAL_MS);
//		usleep(sleepTimeUs);
		timeNow = std::chrono::system_clock::now();
		// odrzucenie zaklocen 1 impulsowych
		imp2 = !getImpulsState();
		if(imp1 == imp2) impuls = imp1;
		imp1 = imp2;
		//		impuls = !getImpulsState();        // j.w.
		tarcza = !getTarczaState();        // niski stan to zadzialanie
		if(tarcza || impuls ){                                    // tarcza w uzyciu?
			tarczaTimeStamp = timeNow;  //#timeout dla tarczy
		}else{
			if ((timeNow - tarczaTimeStamp) > TarczaDelayMaxMs){
				if(impulsy1 > 0){
					if (impulsy1 > 9) impulsy1 = 0;
					impulsy1 += '0';
//					std::chrono::duration<float, std::milli> tm = timeNow - tarczaTimeStamp;
//					LOG(tm.count());
//					cout << std::to_string(tm) << endl << std::flush;
					//LOG("dial: " + std::to_string(impulsy1)); //LOG(impulsy1);
					pipeWrite(&impulsy1,1);
					impulsy1 = 0;
				}
				continue;       // z powrotem jesli timeout tarczy uplynat
			}
		}
		//# tarcza w uzyciu lub nie uplynal timeout

		if(impuls == lastImpulsState)   // czy nie zbocze impulsu?
			continue;                                       // wroc bo nic sie nie zmienilo
		else{
			lastImpulsState = impuls;       // zapamietaj stan
			if (lastImpulsState){           // jesli to zbocze narastajace
				impulsy1++;                              // to inkrementuj impulsy
				//LOG((timeNow.time_since_epoch().count()/1000));

			}else{
				//LOG((timeNow.time_since_epoch().count()/1000));
			}
		}
	}
}



