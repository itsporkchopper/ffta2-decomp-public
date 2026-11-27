#include "types.h"

typedef struct { u8 pad[0xa]; u16 h; } O;
extern s32 ResourceLoad_GetEntryDataHeader(void);
extern u32 EventScript_GetEntryDataHeaderValue(s32);
extern u8 *UnitRoster_GetArray(void);
extern void MI_CpuFill8(void *, s32, s32);
extern u32 Unit_GetProperty(void *, s32);
extern void Array_SortRecordsWithWorkspace(void *, void *, s32, s32, void *);
extern void Battle_CompareEntryPlacementUnitsByBattleSlotIndex(void);
extern void BitArray_Set(u32, s32, s32);
extern void ResourceLoad_GetEntryPlacementTile(s32, u8 *, u8 *);
extern s32 ResourceLoad_GetEntryPlacementTileCount(void);
extern s32 Battle_FindUnitAtTile(u32, u32);
extern void Unit_PlaceInBattle(void *, u32, u32, u32);
extern u8 *Battle_GetContext(void);
extern void UnitActor_GetOrCreateDefault(u8 *, void *);

static inline BOOL t800(void *o) { return (Unit_GetProperty(o, 8) & 0x800) != 0; }

#pragma opt_lifetimes off
s32 Battle_PlaceFlaggedRosterUnitsAtEntryTiles(void)
{
    u8 buf[0x64];
    void *arr[12];
    u8 pr[2];
    s32 res;
    s32 c;
    u32 key;
    u8 *q;
    s32 i;
    s32 k;
    s32 n;
    s32 found;
    c = ResourceLoad_GetEntryDataHeader();
    n = 0;
    res = 0;
    if (c == 0) {
        return n;
    }
    key = EventScript_GetEntryDataHeaderValue(0) & 0xff;
    q = UnitRoster_GetArray();
    MI_CpuFill8(arr, 0, 0x30);
    i = 0;
    goto c1;
b1:
    if (t800(q)) {
        arr[n] = q;
        n++;
    }
    i++;
    q += 0x11c;
c1:
    if (i < 0x18) goto b1;
    Array_SortRecordsWithWorkspace(buf, arr, 4, n, (void *)Battle_CompareEntryPlacementUnitsByBattleSlotIndex);
    i = 0;
    goto c2;
b2:
    q = arr[i];
    ((O *)q)->h &= ~0x800;
    *(q + 4) = 0;
    BitArray_Set(Unit_GetProperty(q, 0x27), 1, 0);
    found = 0;
    k = 0;
    pr[1] = 0;
    pr[0] = 0;
    goto c3;
b3:
    ResourceLoad_GetEntryPlacementTile(k, &pr[1], &pr[0]);
    if (Battle_FindUnitAtTile(pr[1], pr[0]) == 0) {
        found = 1;
        goto after;
    }
    k++;
c3:
    if (k < ResourceLoad_GetEntryPlacementTileCount()) goto b3;
after:
    if (found != 0) {
        u32 a = Unit_GetProperty(q, 0x1d);
        u32 b = Unit_GetProperty(q, 0x1e);
        if (a < (b >> 2)) {
            BitArray_Set(Unit_GetProperty(q, 0x27), 3, 1);
        }
        Unit_PlaceInBattle(q, pr[1], pr[0], key);
        UnitActor_GetOrCreateDefault(Battle_GetContext() + 0x1b8 + 0x9c00, q);
        res = 1;
    }
    i++;
c2:
    if (i < n) goto b2;
    return res;
}
