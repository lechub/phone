/*
 * config.h
 *
 *  Created on: 07.11.2016
 *      Author: lechu
 */

#ifndef CONFIG_H_
#define CONFIG_H_

#define LOG_ACTIVE 1
#define LOG_LEVEL 2

#include "mylog.h"
#include <vector>
#include <string>
#include "MpvClient.hpp"


constexpr char const * configFile = "config.txt";
constexpr int MAX_CONFIG_LINE_LENGTH = 100;

constexpr int buttonsCount = 10;

extern int pinsButtGpioNr[buttonsCount];        //= {21, 20, 26, 16, 19, 13, 27, 18, 17, 15,};

constexpr int pinSrodek = 22;
constexpr int pinSluchawka = 14;

constexpr int pinImpuls = 23;
constexpr int pinTarcza = 4;

constexpr int pinLed1 = 6;
constexpr int pinLed2 = 5;

extern std::string PLAY_CMD;    
extern std::string STOP_CMD;    // = "pkill omxplayer";
extern MpvClient mpv;

constexpr int MAX_ILOSC_CYFR = 10;

typedef std::vector<unsigned char> Cyfry;

//#include "Scenario.h"
class Scenario;
extern vector<Scenario *>  scenarios;

void readConfig();

//void allPinSetup();

std::string printScenarios();



#endif /* CONFIG_H_ */



/*


TabelaNagran = {}
kodStartu = [3,1,6,5]

PLAY_CMD = "omxplayer "
STOP_CMD = "pkill omxplayer"

pinsIn = {
            '1': 21, '2': 20, '3': 26, '4': 16, '5': 19,
            '6': 13, '7': 27, '8': 18, '9': 17, '10': 15,
            'srodek': 22, 'sluchawka': 14,
            'impuls' : 23, 'tarcza' : 4
            }
pinLed1 = 6
pinLed2 = 5

TabelaNagran = {}

def readConfigFile():
    configFile = open('config.txt', 'r')
    #wyniki = []
    for line in configFile:
        elements = line.split()
        if not elements:
            continue
        if elements[0] == "START:":
            kod = "".join(elements[1:])
            if kod:
                kodStartu = eval(kod)
                log("kod z pliku: " + str(kod))
            continue
        if elements[0] != 'TEL:':
            continue
        if len(elements) < 2:
            continue
        TabelaNagran[elements[1]] = elements[2]
    log("readConfigFile: " + str(TabelaNagran))
    log("kodstartu: " + str(kodStartu))

def initGpio():
    GPIO.setwarnings(False)
    GPIO.setmode(GPIO.BCM)
    GPIO.setup(list(pinsIn.values()), GPIO.IN, pull_up_down=GPIO.PUD_UP)
    GPIO.setup(pinLed1, GPIO.OUT)
    GPIO.setup(pinLed2, GPIO.OUT)
    log("GPIO is set")


def deinit():
    GPIO.cleanup()
    log("GPIO cleanup")

def isPushed(key):
    pin = pinsIn.get(key)
    if not pin:
        return None
    return not GPIO.input(pin)

def setLed1(newState):
    if newState:
        GPIO.output(pinLed1, 1)
    else:
        GPIO.output(pinLed1, 0)
    log("LED1 is: " + str(newState))


def setLed2(newState):
    if newState:
        GPIO.output(pinLed2, 1)
    else:
        GPIO.output(pinLed3, 0)
    log("LED2 is: " + str(newState))


def log(text):
    if not logIsOn:
        return
    print(text)


def mainLoop():
    pass




 * */
