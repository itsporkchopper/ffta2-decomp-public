#include "types.h"
typedef struct { u8 p[0x28]; u32 a[1]; } O;
u32 UnitList_GetFilteredBattleUnitAtIndex(u8 *o, s32 i)
{
    u32 v = 0;
    if (*(s16 *)(o + 0x70) > i) v = *(u32 *)(o + 0x28 + i * 4);
    return v;
}
