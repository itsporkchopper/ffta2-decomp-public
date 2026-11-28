#include "types.h"

extern s32 Unit_HasResettableType(s32);
extern void Unit_GetTilePosition(s32, u8 *, u8 *);
extern s32 Map_IsTileCellValid(u8, u8);
extern u32 Map_GetMaskedTileFlags(u8, u8);
extern s32 Unit_CalculateDerivedProperty(s32, s32, s32);

typedef struct { u8 tileY, tileX; } UnitTypeResetTilePosition;

s32 Unit_CanResetMappedTypeAtCurrentTile(s32 unit)
{
    UnitTypeResetTilePosition tilePosition;
    u32 maskedTileFlags, m;
    if (Unit_HasResettableType(unit) != 0) {
        Unit_GetTilePosition(unit, &tilePosition.tileX, &tilePosition.tileY);
        if (Map_IsTileCellValid(tilePosition.tileX, tilePosition.tileY) == 0) return 0;
        maskedTileFlags = Map_GetMaskedTileFlags(tilePosition.tileX, tilePosition.tileY);
        m = maskedTileFlags & 2;
        if (m != 0 || (maskedTileFlags & 0x200) != 0) {
            if (m != 0) {
                if (Unit_CalculateDerivedProperty(unit, 0, 0x5c) == 3) return 1;
            }
            return 0;
        }
        return 1;
    }
    return 0;
}
