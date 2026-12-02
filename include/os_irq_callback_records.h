#ifndef OS_IRQ_CALLBACK_RECORDS_H
#define OS_IRQ_CALLBACK_RECORDS_H

#include "types.h"

enum {
    OS_IRQ_DMA_CALLBACK_COUNT = 4,
    OS_IRQ_TIMER_CALLBACK_COUNT = 4,
    OS_IRQ_CALLBACK_COUNT = OS_IRQ_DMA_CALLBACK_COUNT + OS_IRQ_TIMER_CALLBACK_COUNT,
};

typedef void (*OsIrqCallback)(u32);

typedef struct {
    OsIrqCallback function;
    u32 enabled;
    u32 argument;
} OsIrqCallbackRecord;

extern OsIrqCallbackRecord OSi_IrqCallbackInfo[OS_IRQ_CALLBACK_COUNT];
extern OsIrqCallbackRecord gOsTimerIrqCallbacks[OS_IRQ_TIMER_CALLBACK_COUNT];

#endif
