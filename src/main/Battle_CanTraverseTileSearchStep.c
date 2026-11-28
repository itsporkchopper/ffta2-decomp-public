#include "types.h"
typedef struct { u8 valid; u8 pad[3]; u32 flags; u32 w8; } B;
typedef struct { u8 b0; u8 b1; } S;
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_FindUnitAtTile(void *, u8, u8);
extern s32 Unit_UsesThreeByThreeFootprint();
extern s32 Unit_GetProperty();
extern s32 Unit_IsStateFlagOneClear();
extern s32 Map_GetTileHeightForMovementProfile();
extern s32 abs();
extern s32 Battle_IsTileSearchHeightStepAllowed();
extern s32 Map_GetTileSurfaceConnectionFlags();
extern s32 Battle_GetTileSearchDropLimit();
extern void Map_GetTileInfo(void *, u8, u8);
static inline BOOL is2(S *s) { return ((volatile S *)s)->b1 == 2; }
static inline BOOL bit(void *h, s32 m) { return (Unit_GetProperty(h, 8) & m) != 0; }
BOOL Battle_CanTraverseTileSearchStep(B *a, B *b, s32 c, s32 d, s32 x, s32 y, S *s, u32 fl)
{
    s32 dx, dy;
    s32 sa, sb, sm, k, mx, my, m;
    s32 h;
    s32 h2;
    s32 q1, q2;
    B loc;
    if (a->valid == 0) return 0;
    switch (s->b0) {
    case 0:
    case 1:
        if (a->flags & 0x2000000d) return 0;
        if (a->flags & 0x10) {
            if (s->b1 != 4 && s->b1 != 3) return 0;
        }
        if (a->flags & 0x200) {
            if (s->b1 != 4) return 0;
        }
        h = UnitActor_FindUnitAtTile(Battle_GetContext() + 0x1b8 + 0x9c00, x, y);
        if (h != 0) {
            if (Unit_UsesThreeByThreeFootprint() != 0) return 0;
            if (bit(h, 0x20)) return 0;
            q1 = bit(h, 1) ? 1 : 0;
            q2 = (fl & 2) ? 1 : 0;
            if (q2 != q1) {
                if (Unit_IsStateFlagOneClear(h) != 0) return 0;
            }
        }
        dx = x - c;
        dy = y - d;
        sa = Map_GetTileHeightForMovementProfile(s, a);
        sb = Map_GetTileHeightForMovementProfile(s, b);
        if (abs(dx) <= 1 && abs(dy) <= 1) {
            if (Battle_IsTileSearchHeightStepAllowed(s, sb, sa) != 0) goto one;
            m = Map_GetTileSurfaceConnectionFlags(a, b, (s8)dx, (s8)dy);
            if ((m & ~0xc000) == 0) return 0;
            if (!is2(s)) goto one;
            q1 = (m & ~0x8000) != 0 ? 1 : 0;
            q2 = (m & ~0x4000) != 0 ? 1 : 0;
            if (q2 == q1) goto one;
            return 0;
        }
        if ((u32)sa > (u32)sb) return 0;
        k = Battle_GetTileSearchDropLimit(s) << 4;
        if ((u32)k < (u32)abs(sb - sa)) return 0;
        c += dx >> 1;
        k = d + (dy >> 1);
        Map_GetTileInfo(&loc, c, k);
        if (loc.valid == 0) return 0;
        if (loc.flags & 8) return 0;
        h = Map_GetTileHeightForMovementProfile(s, &loc);
        if ((u32)h > (u32)sb) return 0;
        h2 = UnitActor_FindUnitAtTile(Battle_GetContext() + 0x1b8 + 0x9c00, c, k);
        if (h2 != 0) {
            if (Unit_UsesThreeByThreeFootprint() != 0) return 0;
            q1 = bit(h2, 1) ? 1 : 0;
            q2 = (fl & 2) ? 1 : 0;
            if (q2 != q1) goto c08;
            if (!bit(h2, 0x20)) goto one;
c08:
            if ((u32)(h + 0x40) > (u32)sb) return 0;
        }
one:
        return 1;
    case 2:
        if (a->flags & 8) return 0;
        h = UnitActor_FindUnitAtTile(Battle_GetContext() + 0x1b8 + 0x9c00, x, y);
        if (h != 0) {
            if (Unit_UsesThreeByThreeFootprint() != 0) return 0;
        }
        return 1;
    case 3:
        return 1;
    default:
        return 0;
    }
}
