#include "types.h"

extern s32 func_020106b0(u32);
extern void FS_NotifyArchiveAsyncEnd(u32, u32);

void func_0200c5e8(u32 a)
{
    u32 v;
    if (func_020106b0(a) != 0) {
        v = 5;
    } else {
        v = 0;
    }
    FS_NotifyArchiveAsyncEnd(a, v);
}
