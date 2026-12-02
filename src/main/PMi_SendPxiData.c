#include "types.h"

extern s32 PXI_SendWordByFifo(u32, u32, u32);

void PMi_SendPxiData(u32 word)
{
    while (PXI_SendWordByFifo(8, word, 0) != 0) {
    }
}
