#include "types.h"
extern s32 Map_SetCellFlags();
s32 Map_SetCellHighBitInverted(s32 a, s32 b, s32 c)
{
    return Map_SetCellFlags(a, b, 0x80000000, c == 0);
}
