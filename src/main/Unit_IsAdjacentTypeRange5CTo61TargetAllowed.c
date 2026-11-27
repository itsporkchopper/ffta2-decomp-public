#include "types.h"

extern s32 Unit_GetProperty(s32, s32);
extern void Unit_GetTilePosition(s32, u8 *, u8 *);
extern s32 Battle_FindUnitAtTile(s32, s32);
extern s32 Unit_TestFlagSafe(s32, s32);
extern s32 Unit_IsTypeRange5CTo61(s32);
extern s32 Unit_IsOnTileWithFlags(s32, s32);
extern s32 Unit_AreCurrentFlagsAllowedForAbilityThunk(s32, s32);
extern s32 Battle_IsTileInBothAbilityTileSets(s32, s32, s32, s32, s32, s32, s32);

typedef struct { u8 y, x; } XY;

static inline BOOL zero6(s32 t)
{
    return Unit_GetProperty(t, 6) == 0;
}

static inline BOOL bit8(s32 t, s32 m)
{
    return (Unit_GetProperty(t, 8) & m) != 0;
}

s32 Unit_IsAdjacentTypeRange5CTo61TargetAllowed(s32 a, s32 b)
{
    XY p;
    s32 t;
    u8 x;
    u8 y;
    s32 fl;
    if (zero6(a)) return 0;
    Unit_GetTilePosition(a, &p.x, &p.y);
    x = p.x;
    y = p.y;
    switch (b) {
    case 0: y++; break;
    case 2: x++; break;
    case 3: y--; break;
    case 1: x--; break;
    }
    t = Battle_FindUnitAtTile(x, y);
    fl = 0;
    if (bit8(t, 1)) {
        if (bit8(t, 2)) fl = 1;
    }
    if (fl != 0) fl = 1; else fl = 0;
    if (!zero6(t) && Unit_TestFlagSafe(t, 3) != 0 && Unit_IsTypeRange5CTo61(t) != 0 && fl == 0
        && Unit_IsOnTileWithFlags(t, 2) == 0 && Unit_AreCurrentFlagsAllowedForAbilityThunk(t, 0x34d) != 0) {
        if (Battle_IsTileInBothAbilityTileSets(a, 0, 0x31f, p.x, p.y, (s8)x, (s8)y) != 0) return 1;
    }
    return 0;
}
