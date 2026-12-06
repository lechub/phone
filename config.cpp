/*
 * config.cpp
 *
 *  Created on: 09.11.2016
 *      Author: lechu
 */
#include "config.h"
#include <cstdio>
#include <cstdlib>
#include <sstream>
#include <iostream>
#include <string>
#include <fstream>
#include "Scenario.h"
#include "wiringPi.h"


using namespace std;

std::string PLAY_CMD = "nohup omxplayer ";
std::string STOP_CMD = "pkill omxplayer";

FILE * cfgFileHandle;

vector<Scenario *> scenarios;


void readConfig(){
        LOG("readConfig");
        std::ifstream plikCfg("config.txt");
        if(!plikCfg){
                perror("problem z otwarciem 'config.txt'");
                exit(EXIT_FAILURE);
        }
        LOG("plik 'config.txt' otworzony");

        setlocale(LC_ALL, "en_US.utf8");

        Scenario * actualScenario = nullptr;

        std::string str;
        while (std::getline(plikCfg, str))
        {
                // Process str

                std::istringstream ll(str);
                std::string a1;
                ll >> a1;
                if(a1 == "CYFRY:"){
                        std::string kod;
                        std::string name;
                        ll >> kod;
                        ll >> name;
                        actualScenario = new Scenario(kod,name);
                        scenarios.push_back(actualScenario);
                }else if (a1 == "TEL:"){
                        if (!actualScenario) continue;
                        unsigned int nr;
                        std::string soundFile;
                        ll >> nr;
                        ll >> soundFile;
                        actualScenario->setSoundFile(soundFile, (unsigned char)nr);
                }
        }
        plikCfg.close();
}



int pinsButtGpioNr[buttonsCount]= {21, 20, 26, 16, 19, 13, 27, 18, 17, 15,};


std::string printScenarios(){
    std::string result;
    for (unsigned int i = 0; i<scenarios.size(); i++){
        Scenario *sc = scenarios[i];
        result += sc->print() + '\n';
    }    
    return result;
}


