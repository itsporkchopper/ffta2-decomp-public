#include "types.h"

typedef struct { s32 w[6]; } B;
extern u8 data_0212efb8[];
extern void MI_CpuFill8(void *, s32, s32);
extern void Text_FormatEncodedValue(void *, void *);

u8 *Text_FormatValueToScratch(s32 a)
{
    s32 v;
    B b;
    v = a;
    MI_CpuFill8(&b, 0, 0x18);
    b.w[0] = 2;
    b.w[2] = (s32)&v;
    b.w[3] = 0;
    Text_FormatEncodedValue(data_0212efb8, &b);
    return data_0212efb8;
}
