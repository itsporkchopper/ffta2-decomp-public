#include "types.h"
#pragma opt_strength_reduction off

typedef struct { u32 effectHandle; u16 itemId; u16 c; u32 d; } ItemEffectEntryAccess;
typedef struct { s32 entryCount; ItemEffectEntryAccess entries[1]; } ItemEffectTableAccess;

void *BattleVisual_FindItemEffectResourceEntry(u32 id, ItemEffectTableAccess *resourceTable)
{
    s32 i = 0;
    goto cond;
body:
    if (id == resourceTable->entries[i].itemId) return &resourceTable->entries[i];
    i++;
cond:
    if (i < ((volatile ItemEffectTableAccess *)resourceTable)->entryCount) goto body;
    return 0;
}
