#include "os_irq_callback_records.h"

extern u32 OS_EnableIrqMask(u32);

void OSi_EnterDmaCallback(u32 i, void (*fn)(u32), u32 arg)
{
    u32 b = i + 8;
    OSi_IrqCallbackInfo[i].function = fn;
    OSi_IrqCallbackInfo[i].argument = arg;
    OSi_IrqCallbackInfo[i].enabled = OS_EnableIrqMask(1 << b) & (1 << b);
}
