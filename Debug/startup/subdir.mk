################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../startup/startup_lpc55s16.cpp 

CPP_DEPS += \
./startup/startup_lpc55s16.d 

OBJS += \
./startup/startup_lpc55s16.o 


# Each subdirectory must supply rules for building sources it contributes
startup/%.o: ../startup/%.cpp startup/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C++ Compiler'
	arm-none-eabi-c++ -DCPU_LPC55S16JBD100 -DCPU_LPC55S16JBD100_cm33 -DSDK_OS_BAREMETAL -DSERIAL_PORT_TYPE_UART=1 -DSDK_DEBUGCONSOLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -D__NEWLIB__ -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\board" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\source" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\drivers" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\device" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\CMSIS" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\component\serial_manager" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\utilities" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\component\uart" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\component\lists" -O0 -fno-common -g3 -Wall -c -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -fno-rtti -fno-exceptions -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__NEWLIB__ -fstack-usage -specs=nano.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-startup

clean-startup:
	-$(RM) ./startup/startup_lpc55s16.d ./startup/startup_lpc55s16.o

.PHONY: clean-startup

