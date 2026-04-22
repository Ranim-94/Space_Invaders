################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../core/Application.cpp 

CPP_DEPS += \
./core/Application.d 

OBJS += \
./core/Application.o 


# Each subdirectory must supply rules for building sources it contributes
core/%.o: ../core/%.cpp core/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-core

clean-core:
	-$(RM) ./core/Application.d ./core/Application.o

.PHONY: clean-core

