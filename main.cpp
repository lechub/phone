//============================================================================
// Name        : main.cpp
// Author      : Lechu
// Version     :
// Copyright   : No copy allowed
// Description : Phone symulator
//============================================================================

#include <iostream>
#include <unistd.h>

using namespace std;

#include "config.h"
#include "mygpio.h"
#include "Dial.h"
#include "SplitPrg.h"
#include "phone.h"



int main() {
	LOG("main()");
	readConfig();
	LOG(printScenarios());
	LOG("config file OK");
	if (!setupAllGpio()){
		LOG("Nie udalo sie skonfigurowac GPIO");
		return 1;
	}
	LOG("piny gpio ustawione");


	runCoroutines(phoneLoop(), dialLoop());

	shutdownGpio();
	exit(EXIT_SUCCESS);
}


