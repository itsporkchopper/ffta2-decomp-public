#include "types.h"

extern u32 Unit_GetProperty(void *, s32);
extern void Unit_GetTilePosition(void *, u8 *, u8 *);
extern void *Battle_FindUnitAtTile(u32, u32);
extern s32 Battle_IsTileInBothAbilityTileSets(void *, s32, s32, s32, s32, s32, s32);

static inline BOOL z6(void *o) { return Unit_GetProperty(o, 6) == 0; }
static inline BOOL t20(void *o) { return (Unit_GetProperty(o, 8) & 0x20) != 0; }
static inline BOOL t1000(void *o) { return (Unit_GetProperty(o, 8) & 0x1000) != 0; }

void *Unit_FindAdjacentGeneratedReplacementTarget(void *a)
{
    u8 pr[2];
    void *t;
    s32 fl;
    if (z6(a)) return 0;
    Unit_GetTilePosition(a, &pr[1], &pr[0]);
    t = Battle_FindUnitAtTile((u8)(pr[1] - 1), pr[0]);
    if (!z6(a)) {
        fl = 0;
        if (t20(t)) {
            if (t1000(t)) fl = 1;
        }
        if (fl != 0) {
            if (Battle_IsTileInBothAbilityTileSets(a, 0, 0x31f, pr[1], pr[0], (s8)(u8)(pr[1] - 1), (s8)pr[0]) != 0) return t;
        }
    }
    t = Battle_FindUnitAtTile((u8)(pr[1] + 1), pr[0]);
    if (!z6(a)) {
        fl = 0;
        if (t20(t)) {
            if (t1000(t)) fl = 1;
        }
        if (fl != 0) {
            if (Battle_IsTileInBothAbilityTileSets(a, 0, 0x31f, pr[1], pr[0], (s8)(u8)(pr[1] + 1), (s8)pr[0]) != 0) return t;
        }
    }
    t = Battle_FindUnitAtTile(pr[1], (u8)(pr[0] - 1));
    if (!z6(a)) {
        fl = 0;
        if (t20(t)) {
            if (t1000(t)) fl = 1;
        }
        if (fl != 0) {
            if (Battle_IsTileInBothAbilityTileSets(a, 0, 0x31f, pr[1], pr[0], (s8)pr[1], (s8)(u8)(pr[0] - 1)) != 0) return t;
        }
    }
    t = Battle_FindUnitAtTile(pr[1], (u8)(pr[0] + 1));
    if (!z6(a)) {
        fl = 0;
        if (t20(t)) {
            if (t1000(t)) fl = 1;
        }
        if (fl != 0) {
            if (Battle_IsTileInBothAbilityTileSets(a, 0, 0x31f, pr[1], pr[0], (s8)pr[1], (s8)(u8)(pr[0] + 1)) != 0) return t;
        }
    }
    return 0;
}
