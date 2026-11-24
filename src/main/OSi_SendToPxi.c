#include "types.h"
extern s32 PXI_SendWordByFifo(u32, u32, u32);
void OSi_SendToPxi(u32 n) {
    while (PXI_SendWordByFifo(0xc, n << 8, 0) != 0) {}
}
