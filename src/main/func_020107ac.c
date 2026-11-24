#include "types.h"
extern s32 PXI_SendWordByFifo(u32, u32, u32);
extern void WaitByLoop(u32);
void func_020107ac(u32 a, u32 b) {
    while (PXI_SendWordByFifo(0xe, a, 0) != 0) {
        WaitByLoop(b);
    }
}
