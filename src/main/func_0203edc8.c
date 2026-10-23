#include "types.h"

extern BOOL func_0203edb4(void *o);

BOOL func_0203edc8(u8 *o, s32 f)
{
    BOOL r = func_0203edb4(o);
    if (f != 0) {
        *(u32 *)(o + 0x144) &= ~0x20000;
    } else {
        *(u32 *)(o + 0x144) |= 0x20000;
    }
    return r;
}
