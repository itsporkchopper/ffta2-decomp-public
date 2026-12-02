#include "os_irq_callback_records.h"

extern u32 OS_EnableIrqMask(u32);

void OSi_EnterTimerCallback(u32 i, void (*fn)(u32), u32 arg)
{
    gOsTimerIrqCallbacks[i].function = fn;
    gOsTimerIrqCallbacks[i].argument = arg;
    OS_EnableIrqMask(1 << (i + 3));
    gOsTimerIrqCallbacks[i].enabled = 1;
}
