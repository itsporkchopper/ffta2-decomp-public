#include "types.h"
extern s32 BitArray_Set(u8 *p, s32 a, s32 b);
s32 BattleMenu_DisableEntry(u8 *p, s32 a)
{
    return BitArray_Set(p + 0x3c4 + 0x400, a, 1);
}
