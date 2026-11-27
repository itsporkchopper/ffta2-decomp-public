#include "types.h"

extern u32 Unit_GetProperty(void *, s32);
extern u32 BattleSlot_GetProperty(void *, s32);
extern s32 Battle_IsTileInBothAbilityTileSets(void *, s32, s32, s32, s32, s32, s32);
extern void SaveData_SetTileFlagCode(s32, s32, s32);

static inline BOOL z6(void *o) { return Unit_GetProperty(o, 6) == 0; }
static inline BOOL t20(void *o) { return (Unit_GetProperty(o, 8) & 0x20) != 0; }
static inline BOOL t1000(void *o) { return (Unit_GetProperty(o, 8) & 0x1000) != 0; }

#pragma opt_common_subs off
#pragma opt_lifetimes off
void Unit_MarkAdjacentTileFlagCodes(void *a)
{
    s32 fl;
    u8 x;
    s32 m;
    s32 sy;
    s32 sx;
    u8 y;
    if (z6(a)) return;
    fl = 0;
    if (t20(a)) {
        if (t1000(a)) fl = 1;
    }
    if (fl == 0) return;
    m = Unit_GetProperty(a, 1);
    if (m == 0) return;
    x = BattleSlot_GetProperty((void *)m, 0x2e);
    y = BattleSlot_GetProperty((void *)m, 0x2f);
    sy = (s8)y;
    sx = (s8)x;
    m = x - 1;
    if (Battle_IsTileInBothAbilityTileSets(a, 0, 0x31f, (u8)m, y, sx, sy) != 0) {
        SaveData_SetTileFlagCode(0xf, (u8)m, y);
    }
    m = x + 1;
    if (Battle_IsTileInBothAbilityTileSets(a, 0, 0x31f, (u8)m, y, sx, sy) != 0) {
        SaveData_SetTileFlagCode(0xf, (u8)m, y);
    }
    m = y - 1;
    if (Battle_IsTileInBothAbilityTileSets(a, 0, 0x31f, x, (u8)m, sx, sy) != 0) {
        SaveData_SetTileFlagCode(0xf, x, (u8)m);
    }
    m = y + 1;
    if (Battle_IsTileInBothAbilityTileSets(a, 0, 0x31f, x, (u8)m, sx, sy) != 0) {
        SaveData_SetTileFlagCode(0xf, x, (u8)m);
    }
}
