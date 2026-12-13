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
#include <cstdint>

static constexpr uint32_t PROG_VERSION = 2;
static constexpr uint32_t PROG_SUB_VERSION = 04;

using namespace std;

std::string PLAY_CMD = "nohup mpv ";
std::string STOP_CMD = "pkill mpv";

MpvClient mpv;

FILE * cfgFileHandle;

vector<Scenario *> scenarios;


void readConfig(){
        char version[100];
        std::sprintf(version, "%u.%02u", static_cast<unsigned int>(PROG_VERSION),
                     static_cast<unsigned int>(PROG_SUB_VERSION));
        LOG(std::string("Phone app version ") + version);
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
                }else if (a1 == "PLAY:" || a1 == "STOP:"){
                        std::string command;
                        std::getline(ll, command);
                        const auto commandStart = command.find_first_not_of(" \t");
                        if (commandStart == std::string::npos) continue;
                        command.erase(0, commandStart);
                        if (!command.empty() && command.back() == '\r') command.pop_back();
                        if (a1 == "PLAY:"){
                                PLAY_CMD = command + " ";
                        }else{
                                STOP_CMD = command;
                        }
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


