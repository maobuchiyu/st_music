#pragma once
#ifdef ST_FREERTOS
#ifdef __cplusplus
extern "C" {
#endif
// Task context only. Returns zero until an audio worker is registered.
int audio_notify(void);
void audio_register_current_task(void);
#ifdef __cplusplus
}
#endif
#endif
