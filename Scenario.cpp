/*
 * Scenario.cpp
 *
 *  Created on: 12.11.2016
 *      Author: lechu
 */

#include "Scenario.h"
#include "MpvClient.hpp"
#include "config.h"
#include "mylog.h"
#include "config.h"

//void Scenario::initCyfry(){
//  //cyfry = new vector<char>();
//}

Scenario::Scenario() {
	//initCyfry();
}

Scenario::Scenario(const Cyfry & wzor){
	//initCyfry();
	setCyfry(wzor);
}

Scenario::~Scenario() {
	//if(cyfry) delete(cyfry);
}

Scenario::Scenario(const std::string & wzor){
	//initCyfry();
	wzorToCyfry(wzor);
}

Scenario::Scenario(const std::string & wzor, const std::string & name){
	//initCyfry();
	wzorToCyfry(wzor);
	setName(name);

}

//Cyfry Scenario::getCyfry(){
//	return cyfry;
//}

//void Scenario::setCyfry(std::vector<char> * wzor){
//  *cyfry = *wzor; // kopiowanie
//}
//void Scenario::setCyfry(Cyfry & wzor){
//	cyfry = wzor;   // kopiowanie
//}


std::string Scenario::getSoundFile(unsigned char nr){
	nr--;
	if(nr > buttonsCount-1) return "";
	return sound[nr];
}

void Scenario::setSoundFile(std::string & telSound, unsigned char nr){
	nr--;
	if(nr > buttonsCount-1) return;
	sound[nr] = telSound;
}



void Scenario::wzorToCyfry(const string & wzor){
	cyfry.clear();
	for (unsigned int i= 0; i<wzor.size(); i++ ){
		char znak = wzor[i];
		if ((znak < '0')||(znak > '9')) continue;
		cyfry.push_back(znak);
	}
}

// void Scenario::startPlaying(unsigned char nr) {
// 	std::string cmd = (PLAY_CMD + getSoundFile(nr) + " >/dev/null 2>/dev/null &");
// 	stopPlaying();
// 	LOG("system cmd: " + cmd);
// 	system(cmd.c_str());
// }

void Scenario::startPlaying(unsigned char nr) {
	stopPlaying();
	mpv.play(getSoundFile(nr));
	std::string txt = "cmd: " + std::string("play > ") + getSoundFile(nr);
	LOG( txt);
}

// void Scenario::stopPlaying() const{
// 	std::string cmd = STOP_CMD ;
// 	LOG("system cmd: " + cmd);
// 	system((STOP_CMD).c_str());
// 	//	std::string cmd = STOP_CMD + " &";
// 	//	LOG("system cmd: " + cmd);
// 	//	system((STOP_CMD + " &").c_str());
// }

void Scenario::stopPlaying() const{
	mpv.stop();
	LOG("cmd: stop");
}

//  MpvClient mpv("/tmp/mpvsocket");

std::string Scenario::print()const {
	std::string cyf =  getCyfryStr();
	std::string result = "scenariusz: '" + name + "':\n"
			+ "Cyfry: [" + cyf + "]\n";
	for (int i = 0; i < buttonsCount; i++){
		result.append(std::string("tel.") + std::to_string(i+1) +" plik:'" + this->sound[i] + "'\n");
	}
	return result;
}

std::string Scenario::getCyfryStr()const {
	std::string result;
	for (unsigned int i = 0; i<cyfry.size(); i++){
		result += cyfry[i];
	}
	return result;
}

