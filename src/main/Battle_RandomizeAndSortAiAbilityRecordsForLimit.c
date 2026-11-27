#include "types.h"

typedef struct { u8 pad[8]; s32 f8; u8 pad2[0x10]; } E;

extern s32 Rand_NextU16(void);
extern void Array_SortRecordsWithWorkspace(void *, void *, s32, s32, void *);
extern s32 Battle_CompareAiAbilityLimitPriority();

#pragma opt_strength_reduction off
s32 Battle_RandomizeAndSortAiAbilityRecordsForLimit(E *base, s32 n, s32 m)
{
    u8 buf[0x7c];
    s32 i;
    if (n <= m) return n;
    i = 0;
    goto cond;
body:
    base[i].f8 = Rand_NextU16();
    i++;
cond:
    if (i < n) goto body;
    Array_SortRecordsWithWorkspace(buf, base, 0x1c, n, Battle_CompareAiAbilityLimitPriority);
    return m;
}
