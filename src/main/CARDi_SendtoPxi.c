#include "types.h"
extern s32 PXI_SendWordByFifo(u32, u32, u32);
extern void WaitByLoop(u32);
void CARDi_SendtoPxi(u32 fifoWord, u32 retryWaitLoops) {
    while (PXI_SendWordByFifo(0xe, fifoWord, 0) != 0) {
        WaitByLoop(retryWaitLoops);
    }
}
