#!/bin/sh
#
g++ -std=c++1y -O3 -Wall -lwiringPi -o phone config.cpp Dial.cpp main.cpp mygpio.cpp phone.cpp SplitPrg.cpp Scenario.cpp


