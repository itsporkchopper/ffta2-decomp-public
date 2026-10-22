#include "types.h"

extern void func_02009568(u32, u32);

s32 func_02004f78(u32 p)
{
    if (*(vu32 *)0x4000600 & 0x8000000) {
        return -1;
    }
    func_02009568(0x4000640, p);
    return 0;
}
