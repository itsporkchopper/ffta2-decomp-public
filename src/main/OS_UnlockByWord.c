#include "types.h"

extern s32 OSi_DoUnlockByWord(u32, u32, u32, u32);

s32 OS_UnlockByWord(u32 a, u32 b, u32 c)
{
    return OSi_DoUnlockByWord(a, b, c, 0);
}
