#include "types.h"
extern void MI_CpuFill8(void *p, int v, int n);
extern void Mem_FreeThunk(s32);
void Obj_ResetWindowTextState(u8 *p)
{
    u8 i;
    s32 z;
    *(s32 *)p = 0;
    *(u16 *)(p + 4) = 0;
    if (*(s32 *)(p + 8) != 0) {
        Mem_FreeThunk(*(s32 *)(p + 8));
        *(s32 *)(p + 8) = 0;
    }
    z = 0;
    *(s32 *)(p + 0xc) = z;
    *(s32 *)(p + 0x10) = z;
    *(s32 *)(p + 0x14) = z;
    *(s32 *)(p + 0x18) = z - 1;
    *(s32 *)(p + 0x1c) = z;
    p[0x20] = z;
    MI_CpuFill8(p + 0x24, 0, 0x80);
    MI_CpuFill8(p + 0xa4, 0, 0x20);
    i = 0;
    goto c;
 b: ((s16 *)(p + 0xac))[i] = -1; i++;
 c: if (i < 4) goto b;
    {
        u32 *w = (u32 *)(p + 0xdc);
        *w = (*w & ~1) | 1;
        *w &= ~2;
        *w &= ~4;
        *w &= ~8;
    }
    *(s32 *)(p + 0xc4) = 0;
    *(s32 *)(p + 0xc8) = 0;
    *(s32 *)(p + 0xcc) = 0;
    *(s32 *)(p + 0xd0) = 0;
    *(s32 *)(p + 0xd4) = 0;
    *(s32 *)(p + 0xd8) = 0;
}
