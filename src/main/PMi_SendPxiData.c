#include "types.h"

extern s32 PXI_SendWordByFifo(u32, u32, u32);

void PMi_SendPxiData(u32 a)
{
    while (PXI_SendWordByFifo(8, a, 0) != 0) {
    }
}
