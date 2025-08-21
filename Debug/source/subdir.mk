################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../source/Bootup.cpp \
../source/DRV_8411.cpp \
../source/Driver_ADC.cpp \
../source/Driver_GPIO.cpp \
../source/Driver_Timer.cpp \
../source/I2C_Driver.cpp \
../source/IO_EXPANDER_TCA9535.cpp \
../source/Inflation.cpp \
../source/Keypad.cpp \
../source/LPC55S16_Project.cpp \
../source/SPI.cpp \
../source/STATE_LOOP.cpp \
../source/Service_Settings.cpp \
../source/USART.cpp \
../source/WF100D_Pressure_Sensor.cpp \
../source/alarm_functions.cpp \
../source/battery_24600.cpp \
../source/cpp_config.cpp \
../source/menu_settings.cpp \
../source/power_functions.cpp \
../source/semihost_hardfault.cpp \
../source/seven_segment_display.cpp \
../source/sound.cpp \
../source/vibration_sensor.cpp 

C_SRCS += \
../source/Driver_PWM.c 

CPP_DEPS += \
./source/Bootup.d \
./source/DRV_8411.d \
./source/Driver_ADC.d \
./source/Driver_GPIO.d \
./source/Driver_Timer.d \
./source/I2C_Driver.d \
./source/IO_EXPANDER_TCA9535.d \
./source/Inflation.d \
./source/Keypad.d \
./source/LPC55S16_Project.d \
./source/SPI.d \
./source/STATE_LOOP.d \
./source/Service_Settings.d \
./source/USART.d \
./source/WF100D_Pressure_Sensor.d \
./source/alarm_functions.d \
./source/battery_24600.d \
./source/cpp_config.d \
./source/menu_settings.d \
./source/power_functions.d \
./source/semihost_hardfault.d \
./source/seven_segment_display.d \
./source/sound.d \
./source/vibration_sensor.d 

C_DEPS += \
./source/Driver_PWM.d 

OBJS += \
./source/Bootup.o \
./source/DRV_8411.o \
./source/Driver_ADC.o \
./source/Driver_GPIO.o \
./source/Driver_PWM.o \
./source/Driver_Timer.o \
./source/I2C_Driver.o \
./source/IO_EXPANDER_TCA9535.o \
./source/Inflation.o \
./source/Keypad.o \
./source/LPC55S16_Project.o \
./source/SPI.o \
./source/STATE_LOOP.o \
./source/Service_Settings.o \
./source/USART.o \
./source/WF100D_Pressure_Sensor.o \
./source/alarm_functions.o \
./source/battery_24600.o \
./source/cpp_config.o \
./source/menu_settings.o \
./source/power_functions.o \
./source/semihost_hardfault.o \
./source/seven_segment_display.o \
./source/sound.o \
./source/vibration_sensor.o 


# Each subdirectory must supply rules for building sources it contributes
source/%.o: ../source/%.cpp source/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C++ Compiler'
	arm-none-eabi-c++ -DCPU_LPC55S16JBD100 -DCPU_LPC55S16JBD100_cm33 -DSDK_OS_BAREMETAL -DSERIAL_PORT_TYPE_UART=1 -DSDK_DEBUGCONSOLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -D__NEWLIB__ -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\board" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\source" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\drivers" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\device" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\CMSIS" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\component\serial_manager" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\utilities" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\component\uart" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\component\lists" -O0 -fno-common -g3 -Wall -c -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -fno-rtti -fno-exceptions -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__NEWLIB__ -fstack-usage -specs=nano.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '

source/%.o: ../source/%.c source/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -D__NEWLIB__ -DCPU_LPC55S16JBD100 -DCPU_LPC55S16JBD100_cm33 -DSDK_OS_BAREMETAL -DSERIAL_PORT_TYPE_UART=1 -DSDK_DEBUGCONSOLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\board" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\source" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\drivers" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\device" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\CMSIS" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\component\serial_manager" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\utilities" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\component\uart" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\component\lists" -O0 -fno-common -g3 -Wall -c -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__NEWLIB__ -fstack-usage -specs=nano.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-source

clean-source:
	-$(RM) ./source/Bootup.d ./source/Bootup.o ./source/DRV_8411.d ./source/DRV_8411.o ./source/Driver_ADC.d ./source/Driver_ADC.o ./source/Driver_GPIO.d ./source/Driver_GPIO.o ./source/Driver_PWM.d ./source/Driver_PWM.o ./source/Driver_Timer.d ./source/Driver_Timer.o ./source/I2C_Driver.d ./source/I2C_Driver.o ./source/IO_EXPANDER_TCA9535.d ./source/IO_EXPANDER_TCA9535.o ./source/Inflation.d ./source/Inflation.o ./source/Keypad.d ./source/Keypad.o ./source/LPC55S16_Project.d ./source/LPC55S16_Project.o ./source/SPI.d ./source/SPI.o ./source/STATE_LOOP.d ./source/STATE_LOOP.o ./source/Service_Settings.d ./source/Service_Settings.o ./source/USART.d ./source/USART.o ./source/WF100D_Pressure_Sensor.d ./source/WF100D_Pressure_Sensor.o ./source/alarm_functions.d ./source/alarm_functions.o ./source/battery_24600.d ./source/battery_24600.o ./source/cpp_config.d ./source/cpp_config.o ./source/menu_settings.d ./source/menu_settings.o ./source/power_functions.d ./source/power_functions.o ./source/semihost_hardfault.d ./source/semihost_hardfault.o ./source/seven_segment_display.d ./source/seven_segment_display.o ./source/sound.d ./source/sound.o ./source/vibration_sensor.d ./source/vibration_sensor.o

.PHONY: clean-source

