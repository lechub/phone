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
	//      readConfigFile();
	readConfig();
	LOG(printScenarios());
	LOG("config file OK");
	if (!setupAllGpio()){
		LOG("Nie udalo sie skonfigurowac GPIO");
		return 1;
	}
	LOG("piny gpio ustawione");


	bool isReader = split();        // tutaj robimy fork()

	if (isReader)
		phoneLoop();
	else
		dialLoop();

	shutdownGpio();
	cleanup();
	exit(EXIT_SUCCESS);
}
//cout << "!!!Hello World!!!" << endl; // prints !!!Hello World!!!




