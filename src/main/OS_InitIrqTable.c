#include "types.h"

extern u32 data_027e0060[];

void OS_InitIrqTable(void)
{
    data_027e0060[1] = 0;
    data_027e0060[0] = 0;
}
