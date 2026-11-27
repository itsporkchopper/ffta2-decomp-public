#include "types.h"

typedef struct { s32 f0; s32 f4; u8 *f8; u8 pad[12]; } A;

extern void MI_CpuFill8(void *, s32, u32);
extern void Text_FormatEncodedValue(void *, void *);
extern s32 Text_GetLineWidth(void *, s32);

s32 Text_GetFormattedValueWidth(s32 fmt, ...)
{
    u8 buf[0x40];
    A a;
    MI_CpuFill8(&a, 0, 0x18);
    a.f0 = 2;
    a.f8 = (u8 *)&fmt;
    Text_FormatEncodedValue(buf, &a);
    return Text_GetLineWidth(buf, 0);
}
