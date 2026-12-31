cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME stm32f103project)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME}
    
)

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

set(DSP ${CMAKE_SOURCE_DIR}/Drivers/CMSIS/DSP)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
    BSP/Src/bsp_led.c
    BSP/Src/bsp_key.c
    BSP/Src/bsp_usart.c
    BSP/Src/bsp_adc.c
    BSP/Src/bsp_lcd.c
    BSP/Src/bsp_spectrum.c
    App/Src/key_behavior.c    
    App/Src/spectrum.c
    # Middleware/Src/ringbuffer.c
    # FFT
    ${DSP}/Source/TransformFunctions/arm_rfft_q15.c
    ${DSP}/Source/TransformFunctions/arm_rfft_init_q15.c
    ${DSP}/Source/TransformFunctions/arm_cfft_q15.c
    ${DSP}/Source/TransformFunctions/arm_cfft_radix4_q15.c
    ${DSP}/Source/TransformFunctions/arm_bitreversal2.S
    # 查表資料
    ${DSP}/Source/CommonTables/arm_common_tables.c
    ${DSP}/Source/CommonTables/arm_const_structs.c
    # 視窗相乘、取振幅、sin/cos
    ${DSP}/Source/BasicMathFunctions/arm_mult_q15.c
    ${DSP}/Source/ComplexMathFunctions/arm_cmplx_mag_q15.c
    ${DSP}/Source/FastMathFunctions/arm_sqrt_q15.c
    ${DSP}/Source/FastMathFunctions/arm_sin_q15.c
    ${DSP}/Source/FastMathFunctions/arm_cos_q15.c
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
    Core/Inc
    App/Inc
    BSP/Inc
    ${DSP}/Include
    Middleware/Inc
    Third
    Third/lvgl
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
    ARM_MATH_CM3
)

target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user compile options
    -Wfloat-conversion
    -fstack-protector
    # -mfloat-abi=soft
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx
    m
    # Add user defined libraries
)

target_link_options(${CMAKE_PROJECT_NAME} PRIVATE
    -Wl,--print-memory-usage
)

add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${CMAKE_PROJECT_NAME}>
)

# LVGL
set(LV_CONF_PATH ${CMAKE_SOURCE_DIR}/Third/lv_conf.h CACHE STRING "" FORCE)
add_subdirectory(Third/lvgl)
target_link_libraries(${CMAKE_PROJECT_NAME} lvgl)