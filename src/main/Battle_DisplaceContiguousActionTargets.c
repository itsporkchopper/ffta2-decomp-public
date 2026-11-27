#include "types.h"

extern u32 Battle_GetActionResultList(void *);
extern u32 Battle_GetNextActionResultNode(void *, u32);
extern u32 Battle_GetPrimaryActionUnitList(void *);
extern u32 Battle_GetNextActionUnitEntry(void *, u32);
extern void Dir_GetDelta(u32, u8 *, u8 *);
extern s32 Battle_CollectContiguousUnitsAlongTileStep(void *, s32, s32 *, s32, s32, s32);
extern s32 Battle_CompactAndSortDisplacementUnits(s32 *, s32, s32, s32);
extern s32 Battle_ApplyUnitResultTileDisplacement(void *, void *, s32, s32, s32);
extern void Battle_QueueUnitTileInteractions(void *, void *, s32);
extern void Battle_CancelQueuedUnitStateChanges(void *, s32);
extern u8 *Battle_AppendUnitResultNode(void *, s32, s32);
extern u8 *Unit_GetProperty(s32, s32);
extern s32 Battle_ProcessQueuedUnitTileInteractions(void *, void *, void *, u32);

#pragma opt_lifetimes off
s32 Battle_DisplaceContiguousActionTargets(u8 *a, u8 *b, u8 *c, u32 d)
{
    s32 k;
    s32 n;
    s32 i;
    u32 q;
    s32 m;
    u8 *p;
    u8 *e;
    u8 pr[2];
    s32 arr2[12];
    u32 arr1[12];

    p = (u8 *)Battle_GetActionResultList(b);
    for (;;) {
        if (Battle_GetNextActionResultNode(b, (u32)p) == 0) break;
        p = (u8 *)Battle_GetNextActionResultNode(b, (u32)p);
    }
    n = 0;
    q = Battle_GetPrimaryActionUnitList(p);
    goto c1;
b1:
    arr1[n] = q;
    n++;
    q = Battle_GetNextActionUnitEntry(p, q);
c1:
    if (n < 12 && q != 0) goto b1;
    Dir_GetDelta(p[0x34], &pr[1], &pr[0]);
    m = 0;
    i = 0;
    goto c2;
b2:
    m += Battle_CollectContiguousUnitsAlongTileStep(a, *(s32 *)(arr1[i] + 0x10), &arr2[m], 12 - m, (s8)pr[1], (s8)pr[0]);
    i++;
c2:
    if (i < n) goto b2;
    m = Battle_CompactAndSortDisplacementUnits(arr2, m, *(s32 *)(p + 0x38), p[0x34]);
    i = 0;
    goto c3;
b3:
    {
        e = (u8 *)arr1[i];
        k = Battle_ApplyUnitResultTileDisplacement(a, e, *(s32 *)(p + 0x38), (s8)pr[1], (s8)pr[0]);
        Battle_QueueUnitTileInteractions(a, c, *(s32 *)(e + 0x10));
        if (k != 0) Battle_CancelQueuedUnitStateChanges(c, *(s32 *)(e + 0x10));
    }
    i++;
c3:
    if (i < n) goto b3;
    i = 0;
    goto c4;
b4:
    {
        e = Battle_AppendUnitResultNode(p, 0, 0);
        *(s32 *)(e + 0x10) = arr2[i];
        e[0x1a] = (e[0x1a] & ~0xf) | 1;
        k = Battle_ApplyUnitResultTileDisplacement(a, e, *(s32 *)(p + 0x38), (s8)pr[1], (s8)pr[0]);
        Battle_QueueUnitTileInteractions(a, c, *(s32 *)(e + 0x10));
        if (k != 0) Battle_CancelQueuedUnitStateChanges(c, arr2[i]);
    }
    i++;
c4:
    if (i < m) goto b4;
    Unit_GetProperty(*(s32 *)(p + 0x38), 1)[8] += (s8)pr[1];
    Unit_GetProperty(*(s32 *)(p + 0x38), 1)[9] += (s8)pr[0];
    Battle_QueueUnitTileInteractions(a, c, *(s32 *)(p + 0x38));
    return Battle_ProcessQueuedUnitTileInteractions(b, a, c, d);
}
