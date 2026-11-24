#include "types.h"
extern s32 PXI_SendWordByFifo(u32, u32, u32);
extern void WaitByLoop(u32);
void func_02010b0c(u32 a) {
    while (PXI_SendWordByFifo(0xd, a, 0) != 0) {
        WaitByLoop(1);
    }
}
