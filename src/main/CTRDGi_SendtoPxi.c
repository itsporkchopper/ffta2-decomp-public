#include "types.h"
extern s32 PXI_SendWordByFifo(u32, u32, u32);
extern void WaitByLoop(u32);
void CTRDGi_SendtoPxi(u32 word) {
    while (PXI_SendWordByFifo(0xd, word, 0) != 0) {
        WaitByLoop(1);
    }
}
