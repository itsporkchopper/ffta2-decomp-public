#include "types.h"
extern void MI_CpuFill8(void *p, int v, int n);
typedef struct { u8 p0[8]; s32 f8; s32 fc; u8 p1[0x1a4]; s32 f1b0; u8 p2[0x34]; s32 f1e4; u8 p3[0]; } X;
void Obj_InitBaseState(u8 *o)
{
    MI_CpuFill8(o, 0, 0x274);
    *(s32 *)(o + 8) = -1;
    *(s32 *)(o + 0xc) = -1;
    *(s32 *)(o + 0x1b0) = 0;
    *(s32 *)(o + 0x20c) = 0;
    *(s16 *)(o + 0x1ac) = 0x7fff;
    o[0x196] = 0x1f;
    o[0x197] = 0x10;
    *(s32 *)(o + 0x26c) = 0;
}
