#include "types.h"
typedef struct {
    u32 h;
    u8 x;
    u8 y;
    s16 s6;
    u8 r;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 w;
    u8 hh;
    s32 lim;
} S;
extern s32 abs(s32 x);
extern s32 Map_GetTileInfo(void *out, u8 a, u8 b);
extern s32 Map_GetTileInfoSurfaceHeight(void *p);
extern BOOL Battle_IsTileInfoAllowedForCollection(void *p);
extern BOOL Battle_IsTileInfoAllowedForMapObjectPlacement(void *p);
extern s32 Unit_FootprintContainsTile(u32 h, u8 a, u8 b, u8 c, u8 d);
extern s32 Battle_GetContext(void);
extern s32 UnitActorManager_FindActorCoveringTile(s32 base, u8 a, u8 b);
extern u32 UnitActor_GetUnit(void);
BOOL Battle_IsDiamondTileCandidateAllowed(S *s, s32 x, s32 y) {
    u8 buf[12];
    s32 d1 = abs(x - s->x);
    s32 d2 = abs(y - s->y);
    if (d1 + d2 > s->r) return 0;
    if (x < 0 || y < 0 || x >= s->w || y >= s->hh) return 0;
    if (Map_GetTileInfo(buf, (u8)x, (u8)y) == 0) return 0;
    if (abs(Map_GetTileInfoSurfaceHeight(buf) - s->s6) > s->lim) return 0;
    if (Battle_IsTileInfoAllowedForCollection(buf) == 0) return 0;
    if (s->f1 == 0) {
        if (Unit_FootprintContainsTile(s->h, s->x, s->y, (u8)x, (u8)y) != 0) return 0;
    }
    if (s->f0 != 0) {
        if (Battle_IsTileInfoAllowedForMapObjectPlacement(buf) == 0) return 0;
        if (UnitActorManager_FindActorCoveringTile(Battle_GetContext() + 0x1b8 + 0x9c00, (u8)x, (u8)y) != 0) {
            { u32 r = UnitActor_GetUnit(); if (r != s->h) return 0; }
        }
    }
    return 1;
}
