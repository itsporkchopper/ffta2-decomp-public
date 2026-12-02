#include "types.h"

extern void WaitByLoop(u32);
extern s32 OSi_DoTryLockByWord(u32, u32, u32, u32);

s32 OSi_DoLockByWord(u32 a, u32 b, u32 c, u32 d)
{
    s32 result = OSi_DoTryLockByWord(a, b, c, d);
    if (result <= 0) {
        return result;
    }
    do {
        WaitByLoop(0x400);
        result = OSi_DoTryLockByWord(a, b, c, d);
    } while (result > 0);
    return result;
}
