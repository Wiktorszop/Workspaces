################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Libraries/LCD16x2_4bit_library/LCD16x2_4bit.c 

OBJS += \
./Libraries/LCD16x2_4bit_library/LCD16x2_4bit.o 

C_DEPS += \
./Libraries/LCD16x2_4bit_library/LCD16x2_4bit.d 


# Each subdirectory must supply rules for building sources it contributes
Libraries/LCD16x2_4bit_library/%.o: ../Libraries/LCD16x2_4bit_library/%.c Libraries/LCD16x2_4bit_library/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: AVR Compiler'
	avr-gcc -Wall -Os -fpack-struct -fshort-enums -ffunction-sections -fdata-sections -std=gnu99 -funsigned-char -funsigned-bitfields -mmcu=atmega328p -DF_CPU=16000000UL -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


