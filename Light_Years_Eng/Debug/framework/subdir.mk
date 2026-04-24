################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../framework/Application.cpp 

CPP_DEPS += \
./framework/Application.d 

OBJS += \
./framework/Application.o 


# Each subdirectory must supply rules for building sources it contributes
framework/%.o: ../framework/%.cpp framework/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: GCC C++ Compiler'
	g++ -O0 -g3 -Wall -c -fmessage-length=0 -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-framework

clean-framework:
	-$(RM) ./framework/Application.d ./framework/Application.o

.PHONY: clean-framework

