#include "types.h"

extern s32 PXI_SendWordByFifo(u32, u32, u32);

void func_0200e610(u32 a)
{
    while (PXI_SendWordByFifo(8, a, 0) != 0) {
    }
}
