#include "app.h"
#include "board.h"
#include "main.h"
#include <cstdio>

#ifdef ST_FREERTOS
extern "C" void demo_start();
#endif

static_assert(__FPU_USED == 1, "Hardware FPU required");

namespace {
// Check the startup code ran C++ constructors before main.
volatile bool constructed;
struct Startup {
    Startup() { constructed = true; }
} startup;
}

extern "C" void app_run()
{
    ST_ASSERT(constructed);
    board_cycles_start();
    const auto cpu = HAL_RCC_GetSysClockFreq();
    const auto hclk = HAL_RCC_GetHCLKFreq();
    ST_ASSERT(cpu == 480000000 && hclk == 240000000);
    ST_ASSERT((SCB->CPACR & (0xFu << 20)) == (0xFu << 20));

    char banner[320];
    const int count = std::snprintf(banner, sizeof banner,
        "================================\r\n"
        "          ST MUSIC\r\n"
        "================================\r\n"
        "MCU          STM32H743IIT6\r\n"
        "Board        FK743M2-IIT6\r\n"
        "CPU Clock    %lu MHz\r\n"
        "HCLK         %lu MHz\r\n"
        "FPU          Enabled\r\n"
        "Audio        Not initialized\r\n"
        "System       Ready\r\n"
        "================================\r\n", cpu / 1000000UL, hclk / 1000000UL);
    ST_ASSERT(count > 0 && count < static_cast<int>(sizeof banner));
    board_write(banner);
#ifdef ST_FREERTOS
    demo_start();
    app_fault(__FILE__, __LINE__);
#else
    uint32_t last = HAL_GetTick();
    for (;;) {
        if (HAL_GetTick() - last >= 500U) {
            last += 500U;
            board_toggle_led();
        }
        __WFI();
    }
#endif
}
