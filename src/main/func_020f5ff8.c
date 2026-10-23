#include "types.h"
extern s32 func_020d0bf8(u32);
BOOL func_020f5ff8(u32 x)
{
    if (x >= 0x80) {
        return 0;
    }
    return func_020d0bf8((u16)(x + 0x204)) != 0;
}
