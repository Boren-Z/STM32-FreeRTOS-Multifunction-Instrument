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

# 假如的路径文件添加到include_directories中，文件管理，一般情况下会自动请求。
# Create an executable object type
add_executable(${PROJECT_NAME}
  Drivers/Key.h
  Drivers/Key.c
  User/Keys/Key1.h
  User/Keys/Key1.c
  User/Keys/Key2.h
  User/Keys/Key2.c
  User/Keys/Key3.c
  User/Keys/Key3.h
  User/Keys/Key4.h
  User/Keys/Key4.c
  User/Keys/Key_Down.h
  User/Keys/Key_Up.h
  User/Keys/Key_Down.c
  User/Keys/Key_Up.c
  User/Task/Buzzer_Task.c
  User/Task/Buzzer_Task.h
  Drivers/Buzzer.h
  Drivers/Buzzer.c
  User/Buzzer/Buzzer1.h
  User/Buzzer/Buzzer1.c
  User/Task/LCD_Task.h
  User/Task/LCD_Task.c
  User/LCD/LCD.c
  User/LCD/LCD.h
  User/Task/image_a.h
  User/Task/image_b.h

  )

# Include additional CMake files for flags, components, and files
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/flags.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/components.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/files.cmake)

# Add sources to executable/library
target_sources(${PROJECT_NAME} PRIVATE
  # User defined sources
)

# 假如的路径文件夹添加到include_directories中，主要管理include文件夹，
# Add include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Drivers"
    "${CMAKE_CURRENT_SOURCE_DIR}/User/Keys"
    "${CMAKE_CURRENT_SOURCE_DIR}/User/Task"
    "${CMAKE_CURRENT_SOURCE_DIR}/User/Buzzer"
    "${CMAKE_CURRENT_SOURCE_DIR}/User/LCD"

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

# Add additional linker search directories
target_link_directories(${PROJECT_NAME} PRIVATE
  # Add additional linker search directories here
)

# Add additional linker libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
  # Add additional linker libraries here
)
