#include "types.h"
extern s32 func_0200ac9c(u32, u32, u32);
extern void WaitByLoop(u32);
void func_020107ac(u32 a, u32 b) {
    while (func_0200ac9c(0xe, a, 0) != 0) {
        WaitByLoop(b);
    }
}
