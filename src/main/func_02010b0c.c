#include "types.h"
extern s32 func_0200ac9c(u32, u32, u32);
extern void WaitByLoop(u32);
void func_02010b0c(u32 a) {
    while (func_0200ac9c(0xd, a, 0) != 0) {
        WaitByLoop(1);
    }
}
