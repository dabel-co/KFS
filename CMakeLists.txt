cmake_minimum_required(VERSION 4.2)
project(KFSS C ASM)

set(CMAKE_C_STANDARD 99)

# Tell CMake where to look for header (.h) files
include_directories(include)

# Build the executable using kernel.c instead of main.c
add_executable(KFSS
        src/kernel.c
        include/multiboot.h
        src/framebuffer.c
        include/font8x8.h
        src/idt.c
        src/isr.c
        include/io.h
        src/pic.c
)