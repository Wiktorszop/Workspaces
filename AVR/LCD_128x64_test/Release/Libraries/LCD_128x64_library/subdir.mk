################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Libraries/LCD_128x64_library/128x64_lcd.c 

OBJS += \
./Libraries/LCD_128x64_library/128x64_lcd.o 

C_DEPS += \
./Libraries/LCD_128x64_library/128x64_lcd.d 


# Each subdirectory must supply rules for building sources it contributes
Libraries/LCD_128x64_library/%.o: ../Libraries/LCD_128x64_library/%.c Libraries/LCD_128x64_library/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: AVR Compiler'
	avr-gcc -Wall -Os -fpack-struct -fshort-enums -ffunction-sections -fdata-sections -std=gnu99 -funsigned-char -funsigned-bitfields -mmcu=atmega328p -DF_CPU=16000000UL -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" -c -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


