#include "types.h"
typedef struct { u32 f0; u8 f4; u8 pad5[5]; u16 f_a_lo : 3; u16 b3 : 1; u16 b4 : 1; } O;
extern O *Unit_FindFreeRecord(s32 a);
extern void MI_CpuCopy8(u32 src, O *dst, u32 n);
O *Unit_CloneRecord(u32 src)
{
    O *o = Unit_FindFreeRecord(1);
    if (o == 0)
        return 0;
    MI_CpuCopy8(src, o, 0x11c);
    o->f0 = 0;
    o->f4 = 0;
    o->b3 = 0;
    o->b4 = 1;
    return o;
}
