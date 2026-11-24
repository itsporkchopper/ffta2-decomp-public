#include "types.h"

typedef struct { void (*fn)(u32); u32 flag; u32 arg; } Ent;
extern Ent gOsTimerIrqCallbacks[];
extern u32 OS_EnableIrqMask(u32);

void OSi_EnterTimerCallback(u32 i, void (*fn)(u32), u32 arg)
{
    gOsTimerIrqCallbacks[i].fn = fn;
    gOsTimerIrqCallbacks[i].arg = arg;
    OS_EnableIrqMask(1 << (i + 3));
    gOsTimerIrqCallbacks[i].flag = 1;
}
