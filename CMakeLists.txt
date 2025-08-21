# CROSS COMPILER SETTING
SET(CMAKE_SYSTEM_NAME Generic)
CMAKE_MINIMUM_REQUIRED (VERSION 3.10.0)

# THE VERSION NUMBER
SET (Tutorial_VERSION_MAJOR 1)
SET (Tutorial_VERSION_MINOR 0)

if (DEFINED ENV{SdkRootDirPath})
	SET(SdkRootDirPath "$ENV{SdkRootDirPath}")
endif()

if (NOT DEFINED SdkRootDirPath)
	MESSAGE(FATAL_ERROR "SDK path could not be determined. Please update SdkRootDirPath value from your CMake presets file(s).")
endif()

# ENABLE ASM
ENABLE_LANGUAGE(ASM)

# RESET FLAG VALUES
SET(CMAKE_ASM_FLAGS_DEBUG "")
SET(CMAKE_ASM_FLAGS_RELEASE "")
SET(CMAKE_C_FLAGS_DEBUG "")
SET(CMAKE_C_FLAGS_RELEASE "")
SET(CMAKE_CXX_FLAGS_DEBUG "")
SET(CMAKE_CXX_FLAGS_RELEASE "")
SET(CMAKE_EXE_LINKER_FLAGS_DEBUG "")
SET(CMAKE_EXE_LINKER_FLAGS_RELEASE "")

SET(CMAKE_STATIC_LIBRARY_PREFIX)
SET(CMAKE_STATIC_LIBRARY_SUFFIX)

SET(CMAKE_EXECUTABLE_LIBRARY_PREFIX)
SET(CMAKE_EXECUTABLE_LIBRARY_SUFFIX)

# CURRENT DIRECTORY
SET(ProjDirPath ${CMAKE_CURRENT_SOURCE_DIR})

SET(EXECUTABLE_OUTPUT_PATH ${ProjDirPath}/${CMAKE_BUILD_TYPE})
SET(LIBRARY_OUTPUT_PATH ${ProjDirPath}/${CMAKE_BUILD_TYPE})

set(CMAKE_USER_MAKE_RULES_OVERRIDE "user_override.cmake")

project(LPC55S16_Project)
set(MCUX_SDK_PROJECT_NAME LPC55S16_Project.elf)

include(${ProjDirPath}/flags.cmake)

add_executable(${MCUX_SDK_PROJECT_NAME} "${ProjDirPath}/component/uart/fsl_adapter_usart.c"
"${ProjDirPath}/component/uart/fsl_adapter_uart.h"
"${ProjDirPath}/component/serial_manager/fsl_component_serial_port_uart.h"
"${ProjDirPath}/component/serial_manager/fsl_component_serial_port_uart.c"
"${ProjDirPath}/component/serial_manager/fsl_component_serial_port_internal.h"
"${ProjDirPath}/component/serial_manager/fsl_component_serial_manager.h"
"${ProjDirPath}/component/serial_manager/fsl_component_serial_manager.c"
"${ProjDirPath}/component/lists/fsl_component_generic_list.h"
"${ProjDirPath}/component/lists/fsl_component_generic_list.c"
"${ProjDirPath}/startup/startup_lpc55s16.cpp"
"${ProjDirPath}/CMSIS/tz_context.h"
"${ProjDirPath}/CMSIS/mpu_armv8.h"
"${ProjDirPath}/CMSIS/core_cm33.h"
"${ProjDirPath}/CMSIS/cmsis_version.h"
"${ProjDirPath}/CMSIS/cmsis_gcc.h"
"${ProjDirPath}/CMSIS/cmsis_compiler.h"
"${ProjDirPath}/source/WF100D_Pressure_Sensor.h"
"${ProjDirPath}/source/WF100D_Pressure_Sensor.cpp"
"${ProjDirPath}/source/vibration_sensor.h"
"${ProjDirPath}/source/vibration_sensor.cpp"
"${ProjDirPath}/source/USART.cpp"
"${ProjDirPath}/source/UART.h"
"${ProjDirPath}/source/STATE_LOOP.h"
"${ProjDirPath}/source/STATE_LOOP.cpp"
"${ProjDirPath}/source/SPI.h"
"${ProjDirPath}/source/SPI.cpp"
"${ProjDirPath}/source/sound.h"
"${ProjDirPath}/source/sound.cpp"
"${ProjDirPath}/source/seven_segment_display.cpp"
"${ProjDirPath}/source/Service_Settings.h"
"${ProjDirPath}/source/Service_Settings.cpp"
"${ProjDirPath}/source/semihost_hardfault.cpp"
"${ProjDirPath}/source/segment_header.h"
"${ProjDirPath}/source/power_functions.h"
"${ProjDirPath}/source/power_functions.cpp"
"${ProjDirPath}/source/menu_settings.h"
"${ProjDirPath}/source/menu_settings.cpp"
"${ProjDirPath}/source/LPC55S16_Project.cpp"
"${ProjDirPath}/source/Keypad.h"
"${ProjDirPath}/source/Keypad.cpp"
"${ProjDirPath}/source/IO_EXPANDER_TCA9535.h"
"${ProjDirPath}/source/IO_EXPANDER_TCA9535.cpp"
"${ProjDirPath}/source/Inflation.h"
"${ProjDirPath}/source/Inflation.cpp"
"${ProjDirPath}/source/I2C_Driver.h"
"${ProjDirPath}/source/I2C_Driver.cpp"
"${ProjDirPath}/source/DRV_8411.h"
"${ProjDirPath}/source/DRV_8411.cpp"
"${ProjDirPath}/source/Driver_Timer.h"
"${ProjDirPath}/source/Driver_Timer.cpp"
"${ProjDirPath}/source/Driver_PWM.h"
"${ProjDirPath}/source/Driver_PWM.c"
"${ProjDirPath}/source/Driver_GPIO.cpp"
"${ProjDirPath}/source/Driver_ADC.h"
"${ProjDirPath}/source/Driver_ADC.cpp"
"${ProjDirPath}/source/cpp_config.cpp"
"${ProjDirPath}/source/Bootup.h"
"${ProjDirPath}/source/Bootup.cpp"
"${ProjDirPath}/source/battery_24600.h"
"${ProjDirPath}/source/battery_24600.cpp"
"${ProjDirPath}/source/alarm_functions.h"
"${ProjDirPath}/source/alarm_functions.cpp"
"${ProjDirPath}/utilities/fsl_str.h"
"${ProjDirPath}/utilities/fsl_str.c"
"${ProjDirPath}/utilities/fsl_debug_console_conf.h"
"${ProjDirPath}/utilities/fsl_debug_console.h"
"${ProjDirPath}/utilities/fsl_debug_console.c"
"${ProjDirPath}/utilities/fsl_assert.c"
"${ProjDirPath}/drivers/fsl_usart.h"
"${ProjDirPath}/drivers/fsl_usart.c"
"${ProjDirPath}/drivers/fsl_reset.h"
"${ProjDirPath}/drivers/fsl_reset.c"
"${ProjDirPath}/drivers/fsl_power.h"
"${ProjDirPath}/drivers/fsl_power.c"
"${ProjDirPath}/drivers/fsl_iocon.h"
"${ProjDirPath}/drivers/fsl_i2c.h"
"${ProjDirPath}/drivers/fsl_i2c.c"
"${ProjDirPath}/drivers/fsl_gpio.h"
"${ProjDirPath}/drivers/fsl_gpio.c"
"${ProjDirPath}/drivers/fsl_flexcomm.h"
"${ProjDirPath}/drivers/fsl_flexcomm.c"
"${ProjDirPath}/drivers/fsl_common_arm.h"
"${ProjDirPath}/drivers/fsl_common_arm.c"
"${ProjDirPath}/drivers/fsl_common.h"
"${ProjDirPath}/drivers/fsl_common.c"
"${ProjDirPath}/drivers/fsl_clock.h"
"${ProjDirPath}/drivers/fsl_clock.c"
"${ProjDirPath}/device/system_LPC55S16.h"
"${ProjDirPath}/device/system_LPC55S16.c"
"${ProjDirPath}/device/LPC55S16_features.h"
"${ProjDirPath}/device/LPC55S16.h"
"${ProjDirPath}/device/fsl_device_registers.h"
"${ProjDirPath}/board/pin_mux.h"
"${ProjDirPath}/board/pin_mux.c"
"${ProjDirPath}/board/peripherals.h"
"${ProjDirPath}/board/peripherals.c"
"${ProjDirPath}/board/clock_config.h"
"${ProjDirPath}/board/clock_config.c"
"${ProjDirPath}/board/board.h"
"${ProjDirPath}/board/board.c"
)




if(${LIBRARY_TYPE} STREQUAL "REDLIB")
    target_include_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE $ENV{ARMGCC_DIR}/redlib/include)
endif()

set(c_include_directories "${ProjDirPath}/board"
"${ProjDirPath}/source"
"${ProjDirPath}/drivers"
"${ProjDirPath}/device"
"${ProjDirPath}/CMSIS"
"${ProjDirPath}/component/serial_manager"
"${ProjDirPath}/utilities"
"${ProjDirPath}/component/uart"
"${ProjDirPath}/component/lists"
)


target_include_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:C>:${c_include_directories}>)

set(cpp_include_directories "${ProjDirPath}/board"
"${ProjDirPath}/source"
"${ProjDirPath}/drivers"
"${ProjDirPath}/device"
"${ProjDirPath}/CMSIS"
"${ProjDirPath}/component/serial_manager"
"${ProjDirPath}/utilities"
"${ProjDirPath}/component/uart"
"${ProjDirPath}/component/lists"
)


target_include_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:${cpp_include_directories}>)

set(include_files "")


target_precompile_headers(${MCUX_SDK_PROJECT_NAME} PRIVATE ${include_files})

set(link_directories "")


set(link_libraries "")


target_link_directories(${MCUX_SDK_PROJECT_NAME} PRIVATE ${link_directories})
target_link_libraries(${MCUX_SDK_PROJECT_NAME} PRIVATE -Wl,--start-group)
target_link_libraries(${MCUX_SDK_PROJECT_NAME} PRIVATE ${TARGET_LINK_SYSTEM_LIBRARIES} ${link_libraries})
target_link_libraries(${MCUX_SDK_PROJECT_NAME} PRIVATE -Wl,--end-group)





