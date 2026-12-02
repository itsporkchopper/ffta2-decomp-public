#include "types.h"

extern void MI_Copy64B(u32, u32);

s32 G3X_GetClipMtx(u32 matrixOut)
{
    if (*(vu32 *)0x4000600 & 0x8000000) {
        return -1;
    }
    MI_Copy64B(0x4000640, matrixOut);
    return 0;
}
