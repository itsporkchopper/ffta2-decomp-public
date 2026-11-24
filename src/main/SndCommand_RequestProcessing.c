#include "types.h"
extern s32 PXI_SendWordByFifo(u32, u32, u32);
void SndCommand_RequestProcessing(void) {
    while (PXI_SendWordByFifo(7, 0, 0) < 0) {}
}
