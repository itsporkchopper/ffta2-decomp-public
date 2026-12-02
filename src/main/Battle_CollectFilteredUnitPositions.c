#include "types.h"
extern u32 *Battle_GetUnitTable(void);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 Unit_GetBattleSlotProperty(u32 unit, s32 propertyId);
static inline BOOL has(u32 unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 Battle_CollectFilteredUnitPositions(u8 *tilePairsOut, u32 sourceUnit, u8 sourceTileX, u8 sourceTileY, s32 flag) {
    s32 includeSourceUnit;
    s32 i;
    s32 n;
    u32 unit;
    includeSourceUnit = flag;
    i = n = 0;
    goto cond;
body:
    unit = Battle_GetUnitTable()[i];
    if (unit == 0) goto next;
    if (!has(unit, 8)) goto next;
    if (has(unit, 0x20)) goto next;
    if (Unit_GetBattleSlotProperty(unit, 0x2e) == 0xff) goto next;
    if (Unit_GetBattleSlotProperty(unit, 0x2f) == 0xff) goto next;
    if (sourceUnit == unit && includeSourceUnit == 0) goto next;
    if (tilePairsOut != 0) {
        if (sourceUnit == unit) {
            tilePairsOut[n * 2] = sourceTileX;
            tilePairsOut[n * 2 + 1] = sourceTileY;
        } else {
            tilePairsOut[n * 2] = Unit_GetBattleSlotProperty(unit, 0x2e);
            tilePairsOut[n * 2 + 1] = Unit_GetBattleSlotProperty(unit, 0x2f);
        }
    }
    n++;
next:
    i++;
cond:
    if (i < 0x12) goto body;
    return n;
}
