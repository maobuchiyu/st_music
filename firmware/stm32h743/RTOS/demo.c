#include "FreeRTOS.h"
#include "task.h"
#include "board.h"
#include "notify.h"

static TaskHandle_t audio_worker;
static TaskHandle_t blink_worker;

// Debugger-visible snapshot. Stack watermarks are in words.
volatile struct {
    uint32_t ticks, cycles, heap_bytes, blink_free, monitor_free;
} monitor_status;

void audio_register_current_task(void)
{
    taskENTER_CRITICAL();
    ST_ASSERT(audio_worker == NULL);
    audio_worker = xTaskGetCurrentTaskHandle();
    taskEXIT_CRITICAL();
}

int audio_notify(void)
{
    taskENTER_CRITICAL();
    TaskHandle_t worker = audio_worker;
    taskEXIT_CRITICAL();
    return worker != NULL && xTaskNotifyGive(worker) == pdPASS;
}

static void blink(void *arg)
{
    (void)arg;
    TickType_t last = xTaskGetTickCount();
    for (;;) {
        xTaskDelayUntil(&last, pdMS_TO_TICKS(500));
        board_toggle_led();
    }
}

static void monitor(void *arg)
{
    (void)arg;
    for (;;) {
        monitor_status.ticks = xTaskGetTickCount();
        monitor_status.cycles = board_cycles();
        monitor_status.heap_bytes = xPortGetFreeHeapSize();
        monitor_status.blink_free = uxTaskGetStackHighWaterMark(blink_worker);
        monitor_status.monitor_free = uxTaskGetStackHighWaterMark(NULL);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void vApplicationMallocFailedHook(void)
{
    app_fault(__FILE__, __LINE__);
}

void vApplicationStackOverflowHook(TaskHandle_t task, char *name)
{
    (void)task;
    (void)name;
    app_fault(__FILE__, __LINE__);
}

void demo_start(void)
{
    ST_ASSERT(xTaskCreate(blink, "LED", 256, NULL, 2, &blink_worker) == pdPASS);
    ST_ASSERT(xTaskCreate(monitor, "Monitor", 384, NULL, 1, NULL) == pdPASS);
    vTaskStartScheduler();
    app_fault(__FILE__, __LINE__);
}
