#include "types.h"
extern void WaitByLoop(u32);
extern void OS_WaitIrq(u32, u32);
void OS_WaitVBlankIntr(void) {
    WaitByLoop(1);
    OS_WaitIrq(1, 1);
}
