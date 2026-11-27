#include "types.h"

extern u32 MapCursor_GetMode(void);
extern void AbilityData_GetRecord(u32 a);
extern void MapCursor_SetModeForAbility(u32 a, u32 b, u32 c);
extern void Battle_SetUnitSelectionEnabled(u32 a);
extern u32 Unit_GetNthWeapon(u32 a, u32 b);
extern s32 Battle_RefreshAbilityTargetHighlights(u8 *a, s32 b, s32 c, s32 d, u8 e, u8 f, s8 g, s8 h, s32 i);
extern void Battle_RunUnitCommandSelection(void *a, void *b, u32 c);
extern void Battle_SetUnitWindowSelectionFromUnit(u32 a, u32 b);
extern u32 Battle_ConfirmAbilityTargetWithCamera(u32 a, u8 *b, u32 c, u32 d, void *e, u8 f, u8 g, u32 h, u32 i, u16 j, u32 k);

#pragma opt_propagation off
#pragma opt_loop_invariants off
typedef struct { u32 w[4]; u32 lo : 6; u32 mid : 18; u32 m : 4; u32 hi : 4; } S;
typedef struct { u8 a; u8 b; u8 pad[2]; u32 c; } O;
typedef struct { u8 pad[0x30]; s16 x; s16 pad2; s16 y; } P;
typedef struct { u8 pad[0x930]; u32 f930; } W;

static inline s32 nz(u32 v){ switch (v) { default: return 1; case 0x10000001: return 0; } }

u32 Battle_RunAbilityChoiceTargetSelection(O *out, u8 *b, u32 c, P *d, u32 *e, S *src, u8 f, u8 g, u32 h)
{
    S s;
    u32 r;
    u32 tk;
    u32 buf[4];
    u32 flag;

    tk = MapCursor_GetMode();
    AbilityData_GetRecord((u16)*e);
    *(u32 *)(b + 0xc930) &= ~1;
    flag = ((W *)(b + 0xc000))->f930 != 0;

    for (;;) {
        MapCursor_SetModeForAbility(c, (u16)*e, 4);
        Battle_SetUnitSelectionEnabled(0);
        r = Unit_GetNthWeapon(c, 0);
        if (Battle_RefreshAbilityTargetHighlights(b, c, r, (u16)*e, (u8)(d->x / 32), (u8)(d->y / 32), (s8)f, (s8)g, 1) == 0) {
            Battle_SetUnitSelectionEnabled(flag);
            MapCursor_SetModeForAbility(c, (u16)*e, tk);
            Battle_SetUnitWindowSelectionFromUnit(0, 1);
            return 0;
        }
        s = *src;
        s.lo = 0xb;
        s.m = f;
        s.hi = g;
        Battle_RunUnitCommandSelection(&s, buf, *(u32 *)(b + 0xc000 + 0x90c));
        Battle_SetUnitSelectionEnabled(flag);
        out->c = buf[3];
        out->a = f;
        out->b = g;
        Battle_SetUnitSelectionEnabled(flag);
        MapCursor_SetModeForAbility(c, (u16)*e, tk);
        if (!nz(buf[0])) {
            Battle_SetUnitWindowSelectionFromUnit(0, 1);
            return 0;
        }
        if (Battle_ConfirmAbilityTargetWithCamera((u32)out, b, c, (u32)d, buf, f, g, h, 0, 0, c) != 0) return 1;
    }
}
