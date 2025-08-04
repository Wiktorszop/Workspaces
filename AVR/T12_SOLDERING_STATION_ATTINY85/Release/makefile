################################################################################
# Automatically-generated file. Do not edit!
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(ASM_DEPS)),)
-include $(ASM_DEPS)
endif
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := T12_SOLDERING_STATION_ATTINY85
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
LSS += \
T12_SOLDERING_STATION_ATTINY85.lss \

FLASH_IMAGE += \
T12_SOLDERING_STATION_ATTINY85.hex \

EEPROM_IMAGE += \
T12_SOLDERING_STATION_ATTINY85.eep \

SIZEDUMMY += \
sizedummy \


# All Target
all: main-build

# Main-build Target
main-build: T12_SOLDERING_STATION_ATTINY85.elf secondary-outputs

# Tool invocations
T12_SOLDERING_STATION_ATTINY85.elf: $(OBJS) $(USER_OBJS) makefile objects.mk $(OPTIONAL_TOOL_DEPS)
	@echo 'Building target: $@'
	@echo 'Invoking: AVR C Linker'
	avr-gcc -Wl,-Map,T12_SOLDERING_STATION_ATTINY85.map -mmcu=attiny85 -o "T12_SOLDERING_STATION_ATTINY85.elf" $(OBJS) $(USER_OBJS) $(LIBS)
	@echo 'Finished building target: $@'
	@echo ' '

T12_SOLDERING_STATION_ATTINY85.lss: T12_SOLDERING_STATION_ATTINY85.elf makefile objects.mk $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: AVR Create Extended Listing'
	-avr-objdump -h -S T12_SOLDERING_STATION_ATTINY85.elf  >"T12_SOLDERING_STATION_ATTINY85.lss"
	@echo 'Finished building: $@'
	@echo ' '

T12_SOLDERING_STATION_ATTINY85.hex: T12_SOLDERING_STATION_ATTINY85.elf makefile objects.mk $(OPTIONAL_TOOL_DEPS)
	@echo 'Create Flash image (ihex format)'
	-avr-objcopy -R .eeprom -R .fuse -R .lock -R .signature -O ihex T12_SOLDERING_STATION_ATTINY85.elf  "T12_SOLDERING_STATION_ATTINY85.hex"
	@echo 'Finished building: $@'
	@echo ' '

T12_SOLDERING_STATION_ATTINY85.eep: T12_SOLDERING_STATION_ATTINY85.elf makefile objects.mk $(OPTIONAL_TOOL_DEPS)
	@echo 'Create eeprom image (ihex format)'
	-avr-objcopy -j .eeprom --no-change-warnings --change-section-lma .eeprom=0 -O ihex T12_SOLDERING_STATION_ATTINY85.elf  "T12_SOLDERING_STATION_ATTINY85.eep"
	@echo 'Finished building: $@'
	@echo ' '

sizedummy: T12_SOLDERING_STATION_ATTINY85.elf makefile objects.mk $(OPTIONAL_TOOL_DEPS)
	@echo 'Invoking: Print Size'
	-avr-size --format=avr --mcu=attiny85 T12_SOLDERING_STATION_ATTINY85.elf
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) $(FLASH_IMAGE)$(ELFS)$(OBJS)$(ASM_DEPS)$(EEPROM_IMAGE)$(S_DEPS)$(SIZEDUMMY)$(S_UPPER_DEPS)$(LSS)$(C_DEPS) T12_SOLDERING_STATION_ATTINY85.elf
	-@echo ' '

secondary-outputs: $(LSS) $(FLASH_IMAGE) $(EEPROM_IMAGE) $(SIZEDUMMY)

.PHONY: all clean dependents

-include ../makefile.targets
