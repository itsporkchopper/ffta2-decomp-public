#include "types.h"

extern s32 OSi_DoLockByWord(u32, u32, u32, u32);

s32 OS_LockByWord(u32 a, u32 b, u32 c)
{
    return OSi_DoLockByWord(a, b, c, 0);
}
