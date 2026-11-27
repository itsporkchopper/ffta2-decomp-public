#include "types.h"
u8 *Battle_GetAiGridCellRecord(u8 *p, s32 x, s32 y)
{
    return p + 0xc + 0x11000 + ((u16)(p[8] * y + x) << 2);
}
