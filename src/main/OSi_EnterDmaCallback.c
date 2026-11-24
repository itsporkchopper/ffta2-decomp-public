#include "types.h"

typedef struct { void (*fn)(u32); u32 flag; u32 arg; } Ent;
extern Ent OSi_IrqCallbackInfo[];
extern u32 OS_EnableIrqMask(u32);

void OSi_EnterDmaCallback(u32 i, void (*fn)(u32), u32 arg)
{
    u32 b = i + 8;
    OSi_IrqCallbackInfo[i].fn = fn;
    OSi_IrqCallbackInfo[i].arg = arg;
    OSi_IrqCallbackInfo[i].flag = OS_EnableIrqMask(1 << b) & (1 << b);
}
