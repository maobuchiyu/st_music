#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
void board_cycles_start(void);
uint32_t board_cycles(void);
void board_toggle_led(void);
void board_write(const char *text);
#ifdef __cplusplus
}
#endif
