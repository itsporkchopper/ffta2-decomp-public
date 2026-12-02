#include "types.h"

typedef struct DisplacementSortEntry {
    s32 unit;
    s32 sortKey;
} DisplacementSortEntry;

extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 abs(s32);
extern void MATH_QSort(void *, s32, s32, void *, s32);
extern s32 Battle_CompareDisplacementSortKeys(void *, void *);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
s32 Battle_CompactAndSortDisplacementUnits(s32 *units, s32 n, s32 actingUnit, s32 direction)
{
    u32 actingUnitTileX = (u8)(s8)Unit_GetBattleSlotProperty(actingUnit, 0x2e);
    u32 actingUnitTileY = (u8)(s8)Unit_GetBattleSlotProperty(actingUnit, 0x2f);
    s32 i;
    s32 j;
    s32 uniqueUnitCount;
    DisplacementSortEntry sortEntries[12];
    i = 0;
    goto c1;
b1:
    if (units[i] != 0) {
        j = 0;
        goto c2;
    b2:
        if (units[j] != 0 && i != j) {
            if (units[i] == units[j]) units[j] = 0;
        }
        j++;
    c2:
        if (j < n) goto b2;
    }
    i++;
c1:
    if (i < n) goto b1;
    uniqueUnitCount = 0;
    i = 0;
    goto c3;
b3:
    if (units[i] != 0) {
        u32 unitTileX, unitTileY;
        sortEntries[uniqueUnitCount].unit = units[i];
        unitTileX = (u8)(s8)Unit_GetBattleSlotProperty(units[i], 0x2e);
        unitTileY = (u8)(s8)Unit_GetBattleSlotProperty(units[i], 0x2f);
        switch (direction) {
        case 0:
        case 2: {
            s32 majorDistance = abs(unitTileY - actingUnitTileY);
            s32 minorDistance = abs(actingUnitTileX - 1 - unitTileX);
            sortEntries[uniqueUnitCount].sortKey = minorDistance + (majorDistance << 8);
            break;
        }
        case 1:
        case 3: {
            s32 majorDistance = abs(unitTileX - actingUnitTileX);
            s32 minorDistance = abs(-1);
            sortEntries[uniqueUnitCount].sortKey = minorDistance + (majorDistance << 8);
            break;
        }
        }
        uniqueUnitCount++;
    }
    i++;
c3:
    if (i < n) goto b3;
    MATH_QSort(sortEntries, uniqueUnitCount, 8, Battle_CompareDisplacementSortKeys, 0);
    i = 0;
    goto c4;
b4:
    units[i] = sortEntries[i].unit;
    i++;
c4:
    if (i < uniqueUnitCount) goto b4;
    return uniqueUnitCount;
}
