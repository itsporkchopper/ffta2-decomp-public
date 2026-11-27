#include "types.h"
typedef struct { u8 p0[0xb]; u8 b; } S;
extern void *__alloca(u32 n);
extern S *AbilityData_GetRecord(s32 c);
extern void UnitActor_GetRenderPositionByUnit(s32 a, s16 *v);
extern s32 Battle_UsesAutomaticUnitCommandInput(s32 a, s32 b);
extern s32 Ability_UsesMapObjectPlacementTargeting(s32 c);
extern void Unit_GetTilePosition(s32 a, u8 *x, u8 *y);
extern s32 Battle_BuildAbilityTileList(u8 *buf, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void Map_GetTileSurfaceWorldPosition(s16 *x, s16 *y, s16 *z, s32 a, s32 b);
extern void Map_ProjectWorldPosition(s16 *x, s16 *y, s16 *z, s32 a, s32 b, s32 c);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Battle_CalculateAbilityTargetCameraPosition(s16 *out, s32 a, u8 b, s32 c, u16 e, s8 f, s8 g)
{
    u8 *buf;
    s16 v[3];
    u8 ya, xa;
    s32 n, i, sx, sy, sz;
    s32 sv = b;
    buf = (u8 *)AbilityData_GetRecord(c);
    UnitActor_GetRenderPositionByUnit(a, v);
    out[0] = v[0] - 0x80;
    out[1] = v[1] - 0x60;
    out[2] = 0;
    if (Battle_UsesAutomaticUnitCommandInput(a, 0) != 0) {
        if (Ability_UsesMapObjectPlacementTargeting(c) != 0) return;
    }
    if (e != 0) return;
    {
        u32 t = ((S *)buf)->b;
        if (t != 1 && t != 4 && t != 5 && t != 8 && t != 0xb && t != 0xd && t != 0xe && t != 0x12 && t != 0x13) goto go;
        return;
    go:;
    }
    Unit_GetTilePosition(a, &ya, &xa);
    n = Battle_BuildAbilityTileList(0, a, sv, c, 1, ya, xa, f, g);
    if (n == 0) return;
    {
        buf = (u8 *)__alloca(n * 2);
        Battle_BuildAbilityTileList(buf, a, sv, c, 1, ya, xa, f, g);
        i = sx = sy = sz = 0;
        goto cond;
    body:
        Map_GetTileSurfaceWorldPosition(&v[0], &v[1], &v[2], buf[i * 2], buf[i * 2 + 1]);
        sx += v[0];
        sy += v[1];
        sz += v[2];
        i++;
    cond:
        if (i < n) goto body;
        {
            s32 ax = sx / n;
            s32 ay = sy / n;
            s32 az = sz / n;
            Map_ProjectWorldPosition(&v[0], &v[1], &v[2], (s16)ax, (s16)ay, (s16)az);
        }
    }
    out[0] = v[0] - 0x80;
    out[1] = v[1] - 0x60;
    out[2] = 0;
}
