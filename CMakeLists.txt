cmake_minimum_required(VERSION 3.15)
project(sound_location C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

include_directories(Core/Inc)

add_executable(sound_location
    Core/Src/main.c
    Core/Src/gcc_phat.c
    Core/Src/localization.c
    Core/Src/adaptive_array.c
    Core/Src/motor_control.c
    Core/Src/spi_capture.c
    Core/Src/uart_output.c
)

if(MSVC)
    target_compile_options(sound_location PRIVATE /W4)
else()
    target_compile_options(sound_location PRIVATE -Wall -Wextra -Wpedantic)
endif()
