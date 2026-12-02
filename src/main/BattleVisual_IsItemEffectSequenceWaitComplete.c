#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
typedef struct { void *effectHandle; u32 b; u32 c; } ItemEffectSequenceEntryAccess;
typedef struct { s32 entryCount; ItemEffectSequenceEntryAccess entries[1]; } ItemEffectSequenceTableAccess;

extern s32 Efx_IsHandleSequenceActive(void *handle, u32 k);

s32 BattleVisual_IsItemEffectSequenceWaitComplete(ItemEffectSequenceTableAccess *resourceTable)
{
    s32 i;
    i = 0;
    goto cond;
body:
    if (Efx_IsHandleSequenceActive(*(void **)((u8 *)resourceTable + 4 + i * 12), 1) != 0) return 0;
    if (Efx_IsHandleSequenceActive(*(void **)((u8 *)resourceTable + 4 + i * 12), 2) != 0) return 0;
    if (Efx_IsHandleSequenceActive(*(void **)((u8 *)resourceTable + 4 + i * 12), 3) != 0) return 0;
    if (Efx_IsHandleSequenceActive(*(void **)((u8 *)resourceTable + 4 + i * 12), 4) != 0) return 0;
    if (Efx_IsHandleSequenceActive(*(void **)((u8 *)resourceTable + 4 + i * 12), 5) != 0) return 0;
    if (Efx_IsHandleSequenceActive(*(void **)((u8 *)resourceTable + 4 + i * 12), 6) != 0) return 0;
    i++;
cond:
    if (i < ((volatile ItemEffectSequenceTableAccess *)resourceTable)->entryCount) goto body;
    return 1;
}
