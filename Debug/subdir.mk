################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../Dial.cpp \
../Scenario.cpp \
../SplitPrg.cpp \
../config.cpp \
../main.cpp \
../mygpio.cpp \
../phone.cpp \
../wiringPi_dummy.cpp 

OBJS += \
./Dial.o \
./Scenario.o \
./SplitPrg.o \
./config.o \
./main.o \
./mygpio.o \
./phone.o \
./wiringPi_dummy.o 

CPP_DEPS += \
./Dial.d \
./Scenario.d \
./SplitPrg.d \
./config.d \
./main.d \
./mygpio.d \
./phone.d \
./wiringPi_dummy.d 


# Each subdirectory must supply rules for building sources it contributes
%.o: ../%.cpp
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -std=c++1y -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


