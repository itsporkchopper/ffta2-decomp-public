#include "types.h"
extern s32 Ability_HasBeyondUnitRelocationOperation(s32 a);
extern void Battle_SetUnitWindowSelection(s32 a, s32 b, s32 c, void *d);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 UnitActor_FindByUnit(void *a, s32 b);
extern void Unit_GetTilePosition(s32 a, u8 *x, u8 *y);
extern s32 Battle_CheckPreviewReactionAbility(void *arr, s32 n, s32 a2, s32 a3, u8 a, u8 b, u8 c, u8 d, s32 e, u16 *p);
extern s32 Battle_CheckFallbackPreviewReactionAbility(void *g, s32 n, s32 o, u8 a, u8 b, u8 x, u8 y, u16 *p);
extern void MapCursor_SetTilePosition(u8 x, u8 y);
typedef struct { u16 a; u16 b; u32 pad : 2; u32 f2 : 1; u32 f3 : 1; } S;
typedef struct { u8 y; u8 x; u16 w; S s; } L;
void Battle_UpdateAbilityTargetWindowAndCursor(u8 *g, s32 n, s32 obj, s32 r4v, u32 p5, u8 A, u8 B, u8 C, u8 D, s32 E, s32 F, s32 G, void *arr, s32 an)
{
    L l;
    s32 t;
    s32 v;
    if (obj == 0 || Ability_HasBeyondUnitRelocationOperation(r4v) != 0) {
        Battle_SetUnitWindowSelection(0, 0, 1, 0);
        return;
    }
    MI_CpuFill8(&l.s, 0, 8);
    t = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, obj);
    l.s.f2 = p5;
    if (t != 0) {
        Unit_GetTilePosition(obj, &l.x, &l.y);
    } else {
        l.x = C;
        l.y = D;
    }
    if (E == 0) {
        t = Battle_CheckPreviewReactionAbility(arr, an, n, obj, A, B, l.x, l.y, r4v, &l.w);
        if (t == 0 && F != 0) {
            t = Battle_CheckFallbackPreviewReactionAbility(g, n, obj, A, B, l.x, l.y, &l.w);
        }
        if (l.w == 0) {
            l.s.a = 0x233d;
        } else {
            l.s.a = l.w + 0xbb8;
            if (t == 0 || G != 0) {
                v = 1;
            } else {
                v = 0;
            }
            l.s.f3 = v;
        }
    }
    Battle_SetUnitWindowSelection(obj, 1, 1, &l.s);
    MapCursor_SetTilePosition(l.x, l.y);
}
