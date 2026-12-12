#pragma once
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
void app_run(void);
__attribute__((noreturn)) void app_fault(const char *file, uint32_t line);
#ifdef __cplusplus
}
#endif

#define ST_ASSERT(expr) do { if (!(expr)) app_fault(__FILE__, __LINE__); } while (0)
