#include "board.h"
#include "app.h"
#include "main.h"
#include <string.h>

extern UART_HandleTypeDef huart1;
const char *volatile fault_file;
volatile uint32_t fault_line;
volatile uint32_t fault_exception;

void app_fault(const char *file, uint32_t line)
{
    __disable_irq();
    fault_file = file;
    fault_line = line;
    fault_exception = __get_IPSR();
    for (;;) { __NOP(); }
}

void HardFault_Handler(void)
{
    app_fault(__FILE__, __LINE__);
}

void board_cycles_start(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->LAR = 0xC5ACCE55UL;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    __DSB();
    __ISB();
    ST_ASSERT(board_cycles() != 0);
}

uint32_t board_cycles(void)
{
    return DWT->CYCCNT;
}

void board_toggle_led(void)
{
    HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
}

void board_write(const char *text)
{
    ST_ASSERT(HAL_UART_Transmit(&huart1, (const uint8_t *)text, strlen(text), 100) == HAL_OK);
}
