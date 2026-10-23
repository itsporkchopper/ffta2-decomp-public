#include "types.h"

void func_0203dbc4(u8 *g, s32 i, u16 *a, u16 *b)
{
    s32 off = i * 0x44;
    u8 *p = g + 0x5c;
    u16 v = *(u16 *)(p + off);
    if (v != 0xffff) {
        *a = v;
        *b = *(u16 *)(g + off + 0x5e);
        return;
    }
    *a = *(u16 *)(g + 0x148);
    *b = *(u16 *)(g + 0x14a);
}
