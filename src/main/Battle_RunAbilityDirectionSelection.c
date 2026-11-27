#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

extern u8 *AbilityData_GetRecord(u32 a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u8 *UnitActor_FindByUnit(u8 *a, u32 b);
extern u8 Unit_GetDirection(u32 a);
extern void UnitActor_GetAnimationId(u8 *a);
extern u8 MapCursor_GetMode(void);
extern void BattleVisual_LoadDirectionCursorFrame(void *a, u32 b);
extern u32 Unit_UsesFixedSpriteFacing(u32 a);
extern void MapCursor_SetModeForAbility(u32 a, u32 b, u32 c);
extern u32 Unit_GetNthWeapon(u32 a, u32 b);
extern u32 Battle_RefreshAbilityTargetHighlights(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 g, s32 h, u32 i);
extern u32 Battle_UsesAutomaticUnitCommandInput(u32 a);
extern void Task_WaitForInputOrTimeout(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern u32 Dir_FromDelta(s32 a, s32 b);
extern u32 Pad_GetPressed(void);
extern u32 Battle_ApplyDirectionTouchInput(u32 a, u8 *b, u8 *c, u8 *d);
extern u32 *func_020a0c74(void);
extern void Sound_PlayMenuEffect(u32 a);
extern void UnitActor_QueueTurnByUnit(u32 a, u32 b, u32 c);
extern void UiTextPanel_HideGroup(u32 a);
extern u32 Battle_TestAbilityTargetArea(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 *l);
extern u32 Battle_RunAbilityTargetSelectionByType(u32 a, u8 *b, u32 c, u8 *d, u32 *e, u32 s, u32 f, u32 g, u32 h, u32 i, u32 j, u32 l, u32 k);
extern void Map_ClearAllTileHighlightCodes(void);
extern void Map_SetTileHighlightDrawingEnabled(u32 a);
extern void SpriteFrame_FreeRuntimeAndClear(void *a);

typedef struct { s8 x; s8 y; } Pr;
typedef struct { Pr e[4]; } T4;
extern const T4 gBattleAbilityDirectionTileOffsets;

typedef struct { u32 w0; s16 h4; s16 h6; s16 h8; u8 dir; u8 pad; u32 w; } X;
typedef struct { u8 pad[0x30]; s16 s30; s16 pad32; s16 s34; u8 pad36[6]; u16 h3c; u16 h3e; u16 h40; } P;
typedef struct { u8 pad[0x18]; u8 b18; u8 b19; } Q;
typedef struct { u32 p[3]; void (*f)(u32); } Vt;
typedef struct { u32 b0 : 1; } Fl;
typedef struct { u8 pad[0xb]; u8 b0b; } CB;

#define PX (p->s30 / 32)
#define PY (p->s34 / 32)

u32 Battle_RunAbilityDirectionSelection(u32 a, u8 *b, u32 c, u32 *d, u32 x, u32 f8, u32 t)
{
    X xx;
    T4 tab;
    u32 v3c;
    u8 b39;
    u8 b38;
    u32 x2;
    u8 dir0;
    u8 tk;
    u32 z28;
    P *p;
    u32 r6;
    u32 r2;
    u32 rr;
    u32 ui;

    tab = gBattleAbilityDirectionTileOffsets;
    switch (((CB *)AbilityData_GetRecord((u16)*d))->b0b) {
    case 0x10:
    case 0x11:
        ui = 0;
        goto lc;
    lb:
        tab.e[ui].x *= 2;
        tab.e[ui].y *= 2;
        ui++;
    lc:
        if (ui < 4) goto lb;
    }
    MI_CpuFill8(&xx, 0, 0x10);
    p = (P *)UnitActor_FindByUnit(b + 0x1b8 + 0x9c00, c);
    dir0 = Unit_GetDirection(c);
    UnitActor_GetAnimationId((u8 *)p);
    tk = MapCursor_GetMode();
    BattleVisual_LoadDirectionCursorFrame(&xx, *(u32 *)(b + 0xc000 + 0x90c));
    if (Unit_UsesFixedSpriteFacing(c) == 0) *(X **)(b + 0xc000 + 0x920) = &xx;
    {
        u16 h4 = p->h3c;
        u16 h6 = p->h3e;
        xx.h6 = h6;
        xx.h4 = h4;
    }
    xx.h8 = p->h40;
    xx.h6 -= 0x20;
    xx.dir = dir0;
    b39 = dir0;
    b38 = dir0;
    MapCursor_SetModeForAbility(t, (u16)*d, 0);
    r2 = f8 ? 0 : Unit_GetNthWeapon(c, 0);
    if (Battle_RefreshAbilityTargetHighlights((u32)b, c, r2, (u16)*d, (u8)PX, (u8)PY, (s8)(tab.e[dir0].x + PX), (s8)(tab.e[dir0].y + PY), 1) == 0) return 0;
    if (Battle_UsesAutomaticUnitCommandInput(t) != 0) {
        Task_WaitForInputOrTimeout(*(u32 *)(b + 0xc000 + 0x90c), 8, 1, 0xa9, 0);
    } else {
        UiTextPanel_Show(0, 3, 0x23de, 0);
        (*(Vt **)(b + 0xc000 + 0x90c))->f(1);
    }
    x2 = x;
    for (;;) {
        if (Battle_UsesAutomaticUnitCommandInput(t) != 0) {
            r6 = 0;
            rr = Dir_FromDelta((s8)((*(Q **)(b + 0xc000 + 0x92c))->b18 - PX), (s8)((*(Q **)(b + 0xc000 + 0x92c))->b19 - PY));
            if (rr != b39) b39 = rr;
            else r6 = 1;
        } else {
            r6 = Pad_GetPressed();
            if ((r6 & 0xf0) == 0) z28 = Battle_ApplyDirectionTouchInput(0, (u8 *)p, &b39, &b38);
            if (z28 != 0) {
                r6 = z28;
                goto norm;
            }
            if (((Fl *)func_020a0c74())->b0 == 0) {
norm:
                if (r6 & 0x20) b39 = 1;
                else if (r6 & 0x10) b39 = 2;
                else if (r6 & 0x40) b39 = 3;
                else if (r6 & 0x80) b39 = 0;
            } else {
                if (r6 & 0x20) b39 = 0;
                else if (r6 & 0x10) b39 = 3;
                else if (r6 & 0x40) b39 = 1;
                else if (r6 & 0x80) b39 = 2;
            }
        }
        if (xx.dir != b39) {
            b38 = 0xff;
            xx.dir = b39;
            Sound_PlayMenuEffect(6);
            UnitActor_QueueTurnByUnit(c, xx.dir, 0);
            r2 = f8 ? 0 : Unit_GetNthWeapon(c, 0);
            Battle_RefreshAbilityTargetHighlights((u32)b, c, r2, (u16)*d, (u8)PX, (u8)PY, (s8)(tab.e[xx.dir].x + PX), (s8)(tab.e[xx.dir].y + PY), 1);
            if (Battle_UsesAutomaticUnitCommandInput(t) != 0) Task_WaitForInputOrTimeout(*(u32 *)(b + 0xc000 + 0x90c), 8, 1, 0xa9, 0);
        } else if (r6 & 2) {
            Sound_PlayMenuEffect(4);
            UnitActor_QueueTurnByUnit(c, dir0, 0);
            UiTextPanel_HideGroup(0);
            r6 = 0;
            goto out;
        } else if (r6 & 1) {
            r2 = f8 ? 0 : Unit_GetNthWeapon(c, 0);
            r6 = Battle_TestAbilityTargetArea((u32)b, c, r2, (u16)*d, (u8)PX, (u8)PY, (u8)(s8)(tab.e[xx.dir].x + PX), (u8)(s8)(tab.e[xx.dir].y + PY), 1, 0, f8, &v3c);
            if (Battle_UsesAutomaticUnitCommandInput(t) != 0) r6 = 1;
            if (r6 == 0) {
                Sound_PlayMenuEffect(10);
            } else {
                UiTextPanel_HideGroup(0);
                Sound_PlayMenuEffect(1);
                *(u32 *)(b + 0xc000 + 0x920) = 0;
                r6 = Battle_RunAbilityTargetSelectionByType(a, b, c, (u8 *)p, d, x2, (u8)(s8)(tab.e[xx.dir].x + PX), (u8)(s8)(tab.e[xx.dir].y + PY), 1, f8, v3c, 0, t);
                if (r6 != 0) goto out;
                if (Unit_UsesFixedSpriteFacing(c) == 0) *(X **)(b + 0xc000 + 0x920) = &xx;
                r2 = f8 ? 0 : Unit_GetNthWeapon(c, 0);
                Battle_RefreshAbilityTargetHighlights((u32)b, c, r2, (u16)*d, (u8)PX, (u8)PY, (s8)(tab.e[xx.dir].x + PX), (s8)(tab.e[xx.dir].y + PY), 1);
                if (Battle_UsesAutomaticUnitCommandInput(t) == 0) UiTextPanel_Show(0, 3, 0x23de, 0);
            }
        }
        (*(Vt **)(b + 0xc000 + 0x90c))->f(1);
    }
out:
    Map_ClearAllTileHighlightCodes();
    Map_SetTileHighlightDrawingEnabled(0);
    *(u32 *)(b + 0xc000 + 0x920) = 0;
    SpriteFrame_FreeRuntimeAndClear(&xx);
    MapCursor_SetModeForAbility(t, (u16)*d, tk);
    return r6;
}
