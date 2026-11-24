#include "types.h"

extern void WaitByLoop(u32);
extern s32 OSi_DoTryLockByWord(u32, u32, u32, u32);

void OSi_DoLockByWord(u32 a, u32 b, u32 c, u32 d)
{
    if (OSi_DoTryLockByWord(a, b, c, d) <= 0) {
        return;
    }
    do {
        WaitByLoop(0x400);
    } while (OSi_DoTryLockByWord(a, b, c, d) > 0);
}
