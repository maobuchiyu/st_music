cmake_minimum_required(VERSION 3.22)
set(CMAKE_PROJECT_NAME stm32h743)
project(stm32h743 LANGUAGES C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
option(ST_FREERTOS "Run the FreeRTOS demo" OFF)

add_executable(stm32h743 App/app.cpp BSP/board.c)
add_subdirectory(cmake/stm32cubemx)
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)
target_link_libraries(stm32h743 stm32cubemx)
target_include_directories(stm32h743 PRIVATE App BSP Audio)
set_property(TARGET stm32h743 APPEND PROPERTY LINK_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/STM32H743xx_FLASH.ld")

if(ST_FREERTOS)
    target_compile_definitions(stm32h743 PRIVATE ST_FREERTOS)
    target_include_directories(stm32h743 PRIVATE RTOS RTOS/Kernel/include RTOS/Kernel/portable)
    target_sources(stm32h743 PRIVATE RTOS/demo.c RTOS/Kernel/tasks.c
        RTOS/Kernel/list.c RTOS/Kernel/queue.c RTOS/Kernel/portable/port.c
        RTOS/Kernel/portable/heap_4.c)
endif()

add_custom_command(TARGET stm32h743 POST_BUILD
    BYPRODUCTS stm32h743.bin stm32h743.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:stm32h743> stm32h743.bin
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:stm32h743> stm32h743.hex
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:stm32h743>
    VERBATIM)
