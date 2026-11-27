#include "types.h"

extern void Map_GetViewPosition(s16 *a, s16 *b);
extern u32 Unit_GetNthWeapon(u32 a, u32 b);
extern void Battle_CalculateAbilityTargetCameraPosition(s16 *o, u32 a, u32 b, u32 c, u32 d, u8 e, u8 f);
extern void Battle_StartFourPointCameraMove(s32 a, s32 b, s32 c);
extern u32 Battle_RunAbilityTargetConfirmation(u32 a, u32 b, u32 c, u32 d, u32 *e, u8 f, u8 g, u32 h, u32 i, u32 j, u32 k);
extern u32 Ability_PrefersTilePairTargetCamera(u32 a);
extern u32 Ability_UsesMapObjectPlacementTargeting(u32 a);
extern void Unit_GetTilePosition(u32 a, u8 *b, u8 *c);
extern void Map_CalculateTilePairViewOffset(s16 *o, u32 a, u32 b, u32 c, u8 d);
extern void UnitActor_GetRenderPositionByUnit(u32 a, s16 *b);
extern u32 MapCursor_GetMode(void);
extern void MapCursor_SetModeForAbility(u32 a, u32 b, u32 c);
extern s32 Battle_GetCameraMoveState(void);

typedef struct { u8 pad[0x90c]; struct { u32 p[3]; void (*f)(u32); } *t; } W;

u32 Battle_ConfirmAbilityTargetWithCamera(u32 a, u8 *b, u32 c, u32 d, u32 *e, u8 f, u8 g, u32 h, u32 i, u16 j, u32 k)
{
    s16 y;
    s16 x;
    s16 pos[3];
    u8 q1;
    u8 q2;
    u32 r;
    u32 tk;

    Map_GetViewPosition(&y, &x);
    if (i == 0) {
        u32 t = Unit_GetNthWeapon(c, 0);
        Battle_CalculateAbilityTargetCameraPosition(pos, c, t, (u16)*e, j, f, g);
        Battle_StartFourPointCameraMove(pos[0], pos[1], 0x10);
    }
    r = Battle_RunAbilityTargetConfirmation(a, (u32)b, c, d, e, f, g, h, i, j, k);
    if (i == 0) {
        if (r == 0) {
            Battle_StartFourPointCameraMove(y, x, 0x10);
        } else if (Ability_PrefersTilePairTargetCamera((u16)*e) != 0 && Ability_UsesMapObjectPlacementTargeting((u16)*e) == 0) {
            Unit_GetTilePosition(c, &q1, &q2);
            Map_CalculateTilePairViewOffset(pos, q1, q2, f, g);
            Battle_StartFourPointCameraMove(pos[0], pos[1], 0x10);
        } else {
            UnitActor_GetRenderPositionByUnit(c, pos);
            Battle_StartFourPointCameraMove(pos[0] - 0x80, pos[1] - 0x78, 0x10);
        }
        tk = MapCursor_GetMode();
        MapCursor_SetModeForAbility(k, (u16)*e, 0);
        goto cond;
body:
        ((W *)(b + 0xc000))->t->f(1);
cond:
        if (Battle_GetCameraMoveState() != 0) goto body;
        MapCursor_SetModeForAbility(k, (u16)*e, tk);
    }
    return r;
}
