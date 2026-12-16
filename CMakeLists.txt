# Set the minimum version of CMake that can be used
cmake_minimum_required(VERSION 3.20)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)
set(CMAKE_C_COMPILER_FORCED TRUE)
set(CMAKE_CXX_COMPILER_FORCED TRUE)

# Set target definition variables required by the toolchain file
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/target.cmake)

# Set the toolchain file for cross-compilation
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/gcc-arm-none-eabi.cmake)

# Project definition
project(FreeRTOS)

# Enable CMake support for ASM and C/CPP languages
enable_language(C ASM)

set(PROJECT_NAME FreeRTOS)

# Create an executable object type
add_executable(${PROJECT_NAME}
  Drivers/Buzzer_Driver/Buzzer.c
  Drivers/Buzzer_Driver/Buzzer.h
  Drivers/Key_Driver/Key.c
  Drivers/Key_Driver/Key.h
  User/Buzzer/Buzzer1.h
  User/Buzzer/Buzzer1.c
  User/DMM/dmm.h
  User/DMM/dmm.c
  User/GUI/dmm_label.h
  User/GUI/dmm_label.c
  User/GUI/pwr_label.h
  User/GUI/pwr_label.c
  User/GUI/signalgenerator_panel.c
  User/GUI/signalgenerator_panel.h
  User/GUI/run_type_panel.h
  User/GUI/run_type_panel.c
  User/GUI/scale_panel.h
  User/GUI/scale_panel.c
  User/GUI/scale_label.h
  User/GUI/scale_label.c
  User/GUI/vernier_panel.h
  User/GUI/vernier_panel.c
  User/GUI/waveform_panel.h
  User/GUI/waveform_panel.c
  User/GUI/vernier_label.h
  User/GUI/vernier_label.c
  User/Oscilloscope/waveform_capture.c
  User/Oscilloscope/waveform_capture.h
  User/Signal_Generator/waveform_generator.h
  User/Signal_Generator/waveform_generator.c
  )

# Include additional CMake files for flags, components, and files
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/flags.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/components.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/files.cmake)

# Add sources to executable/library
target_sources(${PROJECT_NAME} PRIVATE
  # User defined sources
  # "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_adc.c"
  # "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_adc_ex.c"
)

# Automatically compile all HAL driver sources (CubeMX copies in new ones when peripherals are added)
file(GLOB HAL_SRCS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/STM32F1xx_HAL_Driver/Src/*.c")
target_sources(${PROJECT_NAME} PRIVATE ${HAL_SRCS})

# Add include directories
target_include_directories(${PROJECT_NAME} PRIVATE
  # User defined include directories
    "${CMAKE_CURRENT_SOURCE_DIR}/Drivers"
    "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/Buzzer_Driver"
    "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/Key_Driver"

    "${CMAKE_CURRENT_SOURCE_DIR}/User/Keys"
    "${CMAKE_CURRENT_SOURCE_DIR}/User/Task"
    "${CMAKE_CURRENT_SOURCE_DIR}/User/Buzzer"
    "${CMAKE_CURRENT_SOURCE_DIR}/User/LCD"
    "${CMAKE_CURRENT_SOURCE_DIR}/User/DMM"
    "${CMAKE_CURRENT_SOURCE_DIR}/User/GUI"
    "${CMAKE_CURRENT_SOURCE_DIR}/User/Oscilloscope"
    "${CMAKE_CURRENT_SOURCE_DIR}/User/Signal_Generator"


    )

# Compiler options
target_compile_options(${PROJECT_NAME} PRIVATE
  # User defined compiler options
)

# Add additional defined symbols
target_compile_definitions(${PROJECT_NAME} PRIVATE
  # Add additional defined symbols here
)

# Linker options
target_link_options(${PROJECT_NAME} PRIVATE 
  # User defined linker options
)

# Add additional linker libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
  # Add additional linker libraries here
  "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/lcd.a"
)
