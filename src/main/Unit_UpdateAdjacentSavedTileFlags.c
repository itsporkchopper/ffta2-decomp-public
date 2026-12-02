#include "types.h"

extern void Unit_GetTilePosition(s32, u8 *, u8 *);
extern s32 Battle_IsTileInBothAbilityTileSets(s32, s32, s32, s32, s32, s32, s32);
extern void SaveData_UpdateTileFlagRectangle(s32, s32, s32, s32, s32, s32, s32);

void Unit_UpdateAdjacentSavedTileFlags(s32 unit, s32 tileFlagField, s32 setNotClear, s32 flagValue)
{
    u8 pr[2];
    Unit_GetTilePosition(unit, &pr[1], &pr[0]);
    {
        s32 m; s32 u;
        m = (u8)(pr[1] - 1);
        u = pr[0];
        if (Battle_IsTileInBothAbilityTileSets(unit, 0, 0x31f, m, u, (s8)pr[1], (s8)pr[0]) != 0) {
            SaveData_UpdateTileFlagRectangle(tileFlagField, setNotClear, flagValue, m, u, m, u);
        }
    }
    {
        s32 m; s32 u;
        m = (u8)(pr[1] + 1);
        u = pr[0];
        if (Battle_IsTileInBothAbilityTileSets(unit, 0, 0x31f, m, u, (s8)pr[1], (s8)pr[0]) != 0) {
            SaveData_UpdateTileFlagRectangle(tileFlagField, setNotClear, flagValue, m, u, m, u);
        }
    }
    {
        u8 m; u8 u;
        m = pr[0] - 1;
        u = pr[1];
        if (Battle_IsTileInBothAbilityTileSets(unit, 0, 0x31f, u, m, (s8)pr[1], (s8)pr[0]) != 0) {
            SaveData_UpdateTileFlagRectangle(tileFlagField, setNotClear, flagValue, u, m, u, m);
        }
    }
    {
        u8 m; u8 u;
        m = pr[0] + 1;
        u = pr[1];
        if (Battle_IsTileInBothAbilityTileSets(unit, 0, 0x31f, u, m, (s8)pr[1], (s8)pr[0]) != 0) {
            SaveData_UpdateTileFlagRectangle(tileFlagField, setNotClear, flagValue, u, m, u, m);
        }
    }
}
