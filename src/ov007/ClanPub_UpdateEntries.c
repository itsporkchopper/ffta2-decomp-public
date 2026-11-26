#include "types.h"

extern void ClanPub_UpdateEntryEvaluation(u8 *a, s32 i);
extern void ClanPub_InitializeEntryPrefix(u8 *out, u32 id);

#pragma opt_strength_reduction off
void ClanPub_UpdateEntries(u8 *window)
{
    s32 entryIndex = 0;
    window[0x82] = window[0x89];
    goto cond;
body:
    if (((s32)(*(u32 *)(window + 0xa8) << 27)) >> 31) {
        ClanPub_UpdateEntryEvaluation(window, entryIndex);
    } else {
        ClanPub_InitializeEntryPrefix(window + 0xcc + entryIndex * 0x7c, *(u16 *)(window + 0x8c + entryIndex * 2));
    }
    entryIndex++;
cond:
    if (entryIndex < window[0x82]) goto body;
}
#pragma opt_strength_reduction reset
