/*
 * Scenario.h
 *
 *  Created on: 12.11.2016
 *      Author: lechu
 */


#ifndef SCENARIO_H_
#define SCENARIO_H_

#include <vector>
#include <string>
#include <cstdlib>
#include "config.h"

//#include <cstdlib>

class Scenario {
private:
    Cyfry cyfry;
    //void initCyfry();
    std::string name;
    std::string sound[buttonsCount];  //buttonsCount];
    void wzorToCyfry(const std::string & wzor);
    std::string getSoundFile(unsigned char nr);
public:
    Scenario();
    Scenario(const Cyfry & wzor);
    Scenario(const std::string & wzor);
    Scenario(const std::string & wzor, const std::string & name);
    virtual ~Scenario();

    void setName(const std::string newName){ name = newName;}
    std::string getName(){ return name;}
    std::string print() const;
    std::string getCyfryStr() const;
    Cyfry getCyfry() const {return cyfry;}
    void setCyfry(const Cyfry & wzor) { cyfry = wzor; };

    void setSoundFile(std::string & sound, unsigned char nr);
    void startPlaying(unsigned char nr) ;
    void stopPlaying() const;
};

#endif /* SCENARIO_H_ */


