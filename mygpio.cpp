/*
 * mygpio.cpp
 *
 *  Created on: 07.11.2016
 *      Author: lechu
 */

#include <gpiod.hpp>
#include <memory>
#include <exception>
#include <utility>
#include <vector>

#include "mygpio.h"

namespace {
	struct RequestedLine {
		int pin;
		gpiod::line_request request;
	};

	std::unique_ptr<gpiod::chip> gpioChip;
	std::vector<RequestedLine> lines;

	bool requestLine(int pin, bool output){
		try {
			gpiod::line_settings settings;
			settings.set_direction(output
					? gpiod::line::direction::OUTPUT
					: gpiod::line::direction::INPUT);
			settings.set_bias(output
					? gpiod::line::bias::DISABLED
					: gpiod::line::bias::PULL_UP);
			if (output){
				settings.set_output_value(gpiod::line::value::INACTIVE);
			}
			auto request = gpioChip->prepare_request()
					.set_consumer("phone")
					.add_line_settings(static_cast<unsigned int>(pin), settings)
					.do_request();
			lines.push_back({pin, std::move(request)});
			return true;
		} catch (const std::exception& error) {
			LOG("Failed to configure GPIO " << pin << ": " << error.what());
			return false;
		}
	}

	void releaseLines(){
		lines.clear();
		if (gpioChip){
			gpioChip.reset();
		}
	}

	bool readGpio(int pin){
		for (unsigned int i = 0; i < lines.size(); ++i){
			if (lines[i].pin == pin){
				try {
					return lines[i].request.get_value(
							static_cast<unsigned int>(pin))
							== gpiod::line::value::ACTIVE;
				} catch (const std::exception& error) {
					LOG("Failed to read GPIO " << pin << ": " << error.what());
					return false;
				}
			}
		}
		LOG("GPIO " << pin << " has not been configured");
		return false;
	}

	void writeGpio(int pin, bool value){
		for (unsigned int i = 0; i < lines.size(); ++i){
			if (lines[i].pin == pin){
				try {
					lines[i].request.set_value(
							static_cast<unsigned int>(pin),
							value ? gpiod::line::value::ACTIVE
									: gpiod::line::value::INACTIVE);
				} catch (const std::exception& error) {
					LOG("Failed to write GPIO " << pin << ": " << error.what());
				}
				return;
			}
		}
		LOG("GPIO " << pin << " has not been configured");
	}
}

bool setupAllGpio(){
	releaseLines();
	lines.reserve(buttonsCount + 6);
	try {
		gpioChip.reset(new gpiod::chip("/dev/gpiochip0"));
	} catch (const std::exception& error) {
		LOG("Failed to open GPIO chip: " << error.what());
		return false;
	}
	for (unsigned int i = 0; i< buttonsCount; i++){
		if (!requestLine(pinsButtGpioNr[i], false)){
			releaseLines();
			return false;
		}
	}
	const int inputPins[] = {pinSrodek, pinSluchawka, pinImpuls, pinTarcza};
	for (int pin : inputPins){
		if (!requestLine(pin, false)){
			releaseLines();
			return false;
		}
	}
	const int outputPins[] = {pinLed1, pinLed2};
	for (int pin : outputPins){
		if (!requestLine(pin, true)){
			releaseLines();
			return false;
		}
	}
	return true;
}

void shutdownGpio(){
	releaseLines();
}

/**
 * Zwraca aktualny stan pinu przycisku 1..10 - true gdy stan wysoki i false gdy niski
 */
bool getButtonState(unsigned char buttonNr){
	if (buttonNr < 1) return false;
	unsigned char nr = buttonNr-1;
	if (nr >= buttonsCount) return false;
	return readGpio(pinsButtGpioNr[nr]);
}

bool getTarczaState(){
	return readGpio(pinTarcza);
}

bool getImpulsState(){
	return readGpio(pinImpuls);
}

bool getSrodekState(){
	return readGpio(pinSrodek);
}

bool getSluchawkaState(){
	return readGpio(pinSluchawka);
}

void setLed1(bool newState){
	writeGpio(pinLed1, newState);
}

void setLed2(bool newState){
	writeGpio(pinLed2, newState);
}

bool lastButtonsState[buttonsCount];
/**
 * zwraca ostatnie zmiany w klawiszach
 * jesli nie bylo zadnych zmian (czyli buttonsChange[] zawiera same NO_CHANGE - zwraca false)
 */

bool getButtonsChange(PinReading buttonsChange[buttonsCount]){
	bool result = false;
	for (int i = 0; i < buttonsCount; i++ ){
		bool butt = !getButtonState(i+1);// bo nacisniety to ustawiony
		if (lastButtonsState[i] == butt){
			buttonsChange[i] = PinReading::NO_CHANGE;
			continue;
		}else{
			lastButtonsState[i] = butt;
			buttonsChange[i] = (butt ? PinReading::IS_SET : PinReading::IS_CLEARED);
			result = true;
		}
	}
	return result;
}

PinReading getSluchawkaChange(){
	static bool sluchawkaState;
	if (getSluchawkaState() == sluchawkaState){
		return PinReading::NO_CHANGE;
	}
	sluchawkaState = !sluchawkaState;
	return sluchawkaState ? PinReading::IS_SET : PinReading::IS_CLEARED;
}


