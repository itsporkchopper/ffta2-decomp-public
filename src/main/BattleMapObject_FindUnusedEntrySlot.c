#include "types.h"
typedef struct { u32 f0, f4, useCount, tileData, f10; } E;
#pragma opt_strength_reduction off
E *BattleMapObject_FindUnusedEntrySlot(E *entryTable)
{
    u32 i = 0;
    goto cond;
body:
    if (entryTable[i].useCount == 0) return &entryTable[i];
    i++;
cond:
    if (i < 0x18) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
