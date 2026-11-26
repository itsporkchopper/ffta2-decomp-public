#include "types.h"

extern void ClanPub_UpdateEntryEvaluation(u8 *a, s32 i);
extern void ClanPub_InitializeEntryPrefix(u8 *out, u32 id);

#pragma opt_strength_reduction off
void ClanPub_UpdateEntries(u8 *a)
{
    s32 i = 0;
    a[0x82] = a[0x89];
    goto cond;
body:
    if (((s32)(*(u32 *)(a + 0xa8) << 27)) >> 31) {
        ClanPub_UpdateEntryEvaluation(a, i);
    } else {
        ClanPub_InitializeEntryPrefix(a + 0xcc + i * 0x7c, *(u16 *)(a + 0x8c + i * 2));
    }
    i++;
cond:
    if (i < a[0x82]) goto body;
}
#pragma opt_strength_reduction reset
