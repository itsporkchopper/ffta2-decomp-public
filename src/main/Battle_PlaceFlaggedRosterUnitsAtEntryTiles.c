#include "unit.h"
#include "battle_context.h"

extern s32 ResourceLoad_GetEntryDataHeader(void);
extern u32 EventScript_GetEntryDataHeaderValue(s32);
extern Unit *UnitRoster_GetArray(void);
extern void MI_CpuFill8(void *, s32, s32);
extern u32 Unit_GetProperty(void *, s32);
extern void Array_SortRecordsWithWorkspace(void *, void *, s32, s32, void *);
extern void Battle_CompareEntryPlacementUnitsByBattleSlotIndex(void);
extern void BitArray_Set(u32, s32, s32);
extern void ResourceLoad_GetEntryPlacementTile(s32, u8 *, u8 *);
extern s32 ResourceLoad_GetEntryPlacementTileCount(void);
extern s32 Battle_FindUnitAtTile(u32, u32);
extern void Unit_PlaceInBattle(void *, u32, u32, u32);
extern BattleContext *Battle_GetContext(void);
extern void UnitActor_GetOrCreateDefault(u8 *, void *);

static inline BOOL t800(void *unit) { return (Unit_GetProperty(unit, 8) & 0x800) != 0; }

#pragma opt_lifetimes off
s32 Battle_PlaceFlaggedRosterUnitsAtEntryTiles(void)
{
    u8 sortWorkspace[0x64];
    void *flaggedUnits[12];
    u8 placementTile[2];
    s32 placedAnyUnit;
    s32 entryDataHeader;
    u32 placementDirection;
    Unit *unit;
    s32 i;
    s32 k;
    s32 flaggedUnitCount;
    s32 freeTileFound;
    entryDataHeader = ResourceLoad_GetEntryDataHeader();
    flaggedUnitCount = 0;
    placedAnyUnit = 0;
    if (entryDataHeader == 0) {
        return flaggedUnitCount;
    }
    placementDirection = EventScript_GetEntryDataHeaderValue(0) & 0xff;
    unit = UnitRoster_GetArray();
    MI_CpuFill8(flaggedUnits, 0, 0x30);
    i = 0;
    goto c1;
b1:
    if (t800(unit)) {
        flaggedUnits[flaggedUnitCount] = unit;
        flaggedUnitCount++;
    }
    i++;
    unit++;
c1:
    if (i < 0x18) goto b1;
    Array_SortRecordsWithWorkspace(sortWorkspace, flaggedUnits, 4, flaggedUnitCount, (void *)Battle_CompareEntryPlacementUnitsByBattleSlotIndex);
    i = 0;
    goto c2;
b2:
    unit = flaggedUnits[i];
    unit->flags &= ~0x800;
    unit->battleSlotNumber = 0;
    BitArray_Set(Unit_GetProperty(unit, 0x27), 1, 0);
    freeTileFound = 0;
    k = 0;
    placementTile[1] = 0;
    placementTile[0] = 0;
    goto c3;
b3:
    ResourceLoad_GetEntryPlacementTile(k, &placementTile[1], &placementTile[0]);
    if (Battle_FindUnitAtTile(placementTile[1], placementTile[0]) == 0) {
        freeTileFound = 1;
        goto after;
    }
    k++;
c3:
    if (k < ResourceLoad_GetEntryPlacementTileCount()) goto b3;
after:
    if (freeTileFound != 0) {
        u32 currentPrimaryResource = Unit_GetProperty(unit, 0x1d);
        u32 maximumPrimaryResource = Unit_GetProperty(unit, 0x1e);
        if (currentPrimaryResource < (maximumPrimaryResource >> 2)) {
            BitArray_Set(Unit_GetProperty(unit, 0x27), 3, 1);
        }
        Unit_PlaceInBattle(unit, placementTile[1], placementTile[0], placementDirection);
        UnitActor_GetOrCreateDefault((u8 *)&Battle_GetContext()->actorManager, unit);
        placedAnyUnit = 1;
    }
    i++;
c2:
    if (i < flaggedUnitCount) goto b2;
    return placedAnyUnit;
}
