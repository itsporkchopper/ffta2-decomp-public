#include "types.h"

extern void MI_CpuCopy8(u8 *, void *, u32);

u8 *Msg_GetStringFromTable(u8 *base, s32 idx)
{
    u32 v;
    MI_CpuCopy8(base + 6 + idx * 10, &v, 4);
    return base + v;
}
