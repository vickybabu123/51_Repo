################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../board/board.c \
../board/clock_config.c \
../board/peripherals.c \
../board/pin_mux.c 

C_DEPS += \
./board/board.d \
./board/clock_config.d \
./board/peripherals.d \
./board/pin_mux.d 

OBJS += \
./board/board.o \
./board/clock_config.o \
./board/peripherals.o \
./board/pin_mux.o 


# Each subdirectory must supply rules for building sources it contributes
board/%.o: ../board/%.c board/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -D__NEWLIB__ -DCPU_LPC55S16JBD100 -DCPU_LPC55S16JBD100_cm33 -DSDK_OS_BAREMETAL -DSERIAL_PORT_TYPE_UART=1 -DSDK_DEBUGCONSOLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\board" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\source" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\drivers" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\device" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\CMSIS" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\component\serial_manager" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\utilities" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\component\uart" -I"D:\ArulArasan\PRODUCT\DVT\WORKOUTS\2025\AUGUST 2025\19-08-2025\ver 0.55\DVT C++ SUCCESS stage-4\component\lists" -O0 -fno-common -g3 -Wall -c -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m33 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -D__NEWLIB__ -fstack-usage -specs=nano.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-board

clean-board:
	-$(RM) ./board/board.d ./board/board.o ./board/clock_config.d ./board/clock_config.o ./board/peripherals.d ./board/peripherals.o ./board/pin_mux.d ./board/pin_mux.o

.PHONY: clean-board

