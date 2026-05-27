#ifndef STUBS_FREERTOS_H
#define STUBS_FREERTOS_H

#include <stdint.h>

// Stub types so production code compiles on host
typedef void *SemaphoreHandle_t;
typedef void *QueueHandle_t;

#define portMAX_DELAY (uint32_t)0xFFFFFFFF

inline uint32_t xSemaphoreTake(SemaphoreHandle_t, uint32_t) { return 1; }
inline uint32_t xSemaphoreGive(SemaphoreHandle_t) { return 1; }
inline uint32_t xQueueSendToBack(QueueHandle_t, const void *, uint32_t) {
  return 1;
}

#endif