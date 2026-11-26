#include "types.h"

extern u32 gOsIrqWaitQueue[];

void OS_InitIrqTable(void)
{
    gOsIrqWaitQueue[1] = 0;
    gOsIrqWaitQueue[0] = 0;
}
