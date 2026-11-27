#include "types.h"
typedef struct { u8 pad[0x90c]; struct { u8 pad[0xc]; void (*f)(s32); } *p; } Hd;
typedef struct { u8 pad[0x30]; s16 h30; u8 pad2[2]; s16 h34; } Pp;
typedef struct { u32 f0; u32 f4; u8 f8; u8 pad9[3]; u32 fc; } H;
typedef struct { u16 a; u8 b2; u8 pad2; u32 pad3; } S2;
typedef struct { u8 a; u8 b; u16 w; } Out;
typedef struct { u16 pad : 3; u16 f3 : 5; } Out2;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u8 MapCursor_GetMode(void);
extern s32 Battle_SetUnitSelectionEnabled(s32 a);
extern void Battle_DisableCursorHeightWindow(void);
extern s32 Unit_GetNthWeapon(s32 o, s32 k);
extern s32 Battle_RefreshAbilityTargetHighlights(u8 *g, s32 a, s32 b, u16 c, u8 e, u8 f, s8 h, s8 k, s32 d);
extern s32 Battle_CollectAbilityTargetUnits(u32 *out, u8 *g, s32 obj, void *cmp, H *wp, u8 h, u8 k, s32 fl);
extern void UnitActor_SetPalettePulseEnabledForUnitArray(u32 *a, s32 n, s32 v);
extern void Battle_SetUnitWindowSelection(s32 a, s32 b, s32 c, void *d);
extern s32 AbilityData_GetRecord(u32 a);
extern s32 Ability_HasBeyondUnitRelocationOperation(u16 a);
extern void MapCursor_SetModeForAbility(s32 a, u16 b, s32 c);
extern void MapCursor_GetTilePosition(s16 *a, s16 *b, s16 *c);
extern s32 UnitList_FindIndexAtTile(u32 *a, s32 n, u32 x, u32 y);
extern s32 Unit_GetTilePosition(s32 o, u8 *x, u8 *y);
extern void MapCursor_SetTilePosition(u8 x, u8 y);
extern s32 Battle_CalculateAbilityTargetPreview(u8 *g, u16 k, s32 obj, s32 obj2, s16 *p5, s16 *p6, u8 p7, u8 p8, s32 p9, void *buf, s32 cnt);
extern void UiWindow_SetPercentAndValue(u8 a, s16 b);
extern s32 Battle_UsesAutomaticUnitCommandInput(s32 a);
extern void Battle_UpdateAbilityTargetWindowAndCursor(u8 *g, s32 n, s32 obj, u16 r4v, s32 p5, u8 A, u8 B, u8 C, u8 D, s32 E, s32 F, s32 G, void *arr, s32 an);
extern s32 UiWindow_GetSharedMessageWindowState(s32 a);
extern s32 HitRects_InitIndexedStorage(s32 a);
extern void HitRects_Add(s32 h, s32 *r, s32 n);
extern void HitRects_Register(s32 h);
extern s32 UiWindow_GetPercentValueBounds(s32 *r);
extern s32 UiWindow_GetTargetConfirmationHitRect(s32 *r);
extern void Task_WaitForInputOrTimeout(void *o, s32 a, s32 b, s32 c, s32 e);
extern s32 Pad_GetPressed(void);
extern s32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *a, u8 *b);
extern s32 HitRects_FindAt(s32 h, u32 x, u32 y, s32 z);
extern void Sound_PlayMenuEffect(s32 a);
extern void Battle_SetUnitWindowSelectionFromUnit(s32 a, s32 b);
extern void *UnitActorManager_FindActorCoveringTile(void *a, u32 b, u32 c);
extern s32 UnitActor_GetUnit(void *a);
extern s32 Battle_TestAbilityTargetArea(u8 *g, s32 obj, s32 v2, u16 k, u8 a, u8 b, u8 c, u8 d, s32 e, s32 f, s32 p9, s16 *l);
extern void HitRects_Unregister(s32 h);
extern void UiWindow_HidePercentAndValue(void);
extern void Battle_EnableCursorHeightWindow(void);
#pragma opt_propagation off
#pragma opt_lifetimes off

s32 Battle_RunAbilityTargetConfirmation(u8 *outp, u8 *g, s32 obj, Pp *P, H *wp, u8 p6, u8 p7, s32 p8, s32 p9, u16 p10, s32 p11)
{
    s16 s6c;
    u32 (arr138)[18];
    S2 s70;
    u8 (buf88)[0xb0];
    s16 s6a;
    void *ent;
    s32 bf;
    s16 s68;
    s16 s66;
    s32 s78[4];
    s16 s64;
    s16 s62;
    s16 s60;
    s32 i9;
    u8 s57;
    Hd *hd;
    s16 s5e;
    s16 s5c;
    s32 r10;
    u8 s56;
    s16 s5a;
    u8 s55;
    s32 cnt4c;
    u8 irq;
    s32 cnt44;
    s32 flag34;
    s32 t40;
    u8 s54;
    s32 h3c;
    s32 flag38;
    s16 s58;
    s32 flag30;
    s32 v2;
    s32 ok;
    MI_CpuFill8(arr138, 0, 0x48);
    irq = MapCursor_GetMode();
    if (*(u32 *)(g + 0xc930) & 1) {
        flag34 = 1;
    } else {
        flag34 = 0;
    }
    Battle_SetUnitSelectionEnabled(0);
    Battle_DisableCursorHeightWindow();
    if (p10 == 0) {
        if (p9 != 0) {
            v2 = 0;
        } else {
            v2 = Unit_GetNthWeapon(obj, 0);
        }
        if (Battle_RefreshAbilityTargetHighlights(g, obj, v2, wp->f0, (u8)(P->h30 / 32), (u8)(P->h34 / 32), (s8)p6, (s8)p7, 1) == 0) return 0;
    }
    if (wp->f8 == 1 && wp->fc != 0) {
        arr138[0] = wp->fc;
        cnt44 = 1;
        ok = 0;
    } else {
        cnt44 = Battle_CollectAbilityTargetUnits(arr138, g, obj, P, wp, p6, p7, p10);
        UnitActor_SetPalettePulseEnabledForUnitArray(arr138, cnt44, 1);
        if (cnt44 != 0) {
            ok = 1;
        } else {
            ok = 0;
        }
    }
    i9 = 0;
    MI_CpuFill8(&s70, 0, 8);
    if (p9 != 0) {
        s70.a = 0x235b;
    } else if (p10 != 0) {
        s70.a = (u32)p10 + 0x234d;
    } else {
        s70.a = wp->f0 + 0xbb8;
    }
    s70.b2 = 2;
    Battle_SetUnitWindowSelection(obj, 0, 0, &s70);
    AbilityData_GetRecord(wp->f0);
    if (ok == 0 || Ability_HasBeyondUnitRelocationOperation(wp->f0) != 0) {
        MapCursor_SetModeForAbility(p11, wp->f0, 0);
    } else {
        MapCursor_GetTilePosition(&s6a, &s68, &s66);
        i9 = UnitList_FindIndexAtTile(arr138, cnt44, (u8)s6a, (u8)s66);
        if (irq == 0 || i9 < 0) {
            i9 = 0;
            Unit_GetTilePosition(arr138[0], &s57, &s56);
            MapCursor_SetTilePosition(s57, s56);
        }
        MapCursor_SetModeForAbility(p11, wp->f0, 4);
    }
    if (p9 == 0 && cnt44 > 0) {
        t40 = Battle_CalculateAbilityTargetPreview(g, wp->f0, obj, arr138[i9], &s64, &s62, p6, p7, p10 != 0, buf88, 4);
        if (Ability_HasBeyondUnitRelocationOperation(wp->f0) == 0) {
            UiWindow_SetPercentAndValue(s64, s62);
        }
    }
    flag30 = 0;
    if (cnt44 > 1 && Battle_UsesAutomaticUnitCommandInput(p11) == 0) {
        flag30 = 1;
    }
    bf = (p10 != 0);
    r10 = (wp->f8 == 2);
    Battle_UpdateAbilityTargetWindowAndCursor(g, obj, arr138[i9], wp->f0, flag30, (u8)(P->h30 / 32), (u8)(P->h34 / 32), p6, p7, p9, r10, bf, buf88, t40);
    do {
        (*(Hd *)(g + 0xc000 + 0x0)).p->f(1);
    } while (UiWindow_GetSharedMessageWindowState(0) != 4);
    h3c = HitRects_InitIndexedStorage(0);
    if (Battle_UsesAutomaticUnitCommandInput(p11) != 0) {
        s78[0] = 0;
        s78[1] = 0;
        s78[2] = 0x100;
        s78[3] = 0xc0;
        HitRects_Add(h3c, s78, 0x10);
        HitRects_Register(h3c);
    } else if (cnt44 > 0) {
        if (p9 == 0) {
            if (UiWindow_GetPercentValueBounds(s78) != 0) HitRects_Add(h3c, s78, 0x10);
        }
        if (UiWindow_GetTargetConfirmationHitRect(s78) != 0) HitRects_Add(h3c, s78, 0x10);
        HitRects_Register(h3c);
    } else {
        switch ((s32)wp->f0) {
        case 0x198: case 0x199: case 0x19a: case 0x19b: case 0x1c5:
            if (UiWindow_GetTargetConfirmationHitRect(s78) != 0) {
                s78[2] >>= 1;
                HitRects_Add(h3c, s78, 0x10);
                HitRects_Register(h3c);
            }
            break;
        default:
            break;
        }
    }
    cnt4c = (s32)((u32)cnt44 - 1);
    hd = (Hd *)(g + 0xc000);
    for (;;) {
        if (Battle_UsesAutomaticUnitCommandInput(p11) != 0) {
            r10 = 1;
            Task_WaitForInputOrTimeout(hd->p, 0x78, r10, 0xa9, h3c);
            goto L3c50;
        }
        r10 = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (Touch_GetPos(&s55, &s54) != 0) {
                if (HitRects_FindAt(h3c, s55, s54, 0x10) >= 0) {
                    r10 = 1;
                } else {
                    r10 = 2;
                }
            }
        }
        if (cnt44 > 1 && Ability_HasBeyondUnitRelocationOperation(wp->f0) == 0) {
            if (r10 & 0x110) {
                i9 = (s32)((u32)i9 + 1);
                if (i9 >= cnt44) i9 = 0;
                t40 = Battle_CalculateAbilityTargetPreview(g, wp->f0, obj, arr138[i9], &s60, &s5e, p6, p7, p10 != 0, buf88, 4);
                {
                    s32 a = (p10 != 0);
                    s32 b = (wp->f8 == 2);
                Battle_UpdateAbilityTargetWindowAndCursor(g, obj, arr138[i9], wp->f0, flag30, (u8)(P->h30 / 32), (u8)(P->h34 / 32), p6, p7, p9, b, a, buf88, t40);
                }
                Sound_PlayMenuEffect(6);
                if (Ability_HasBeyondUnitRelocationOperation(wp->f0) == 0) {
                    UiWindow_SetPercentAndValue(s60, s5e);
                }
            } else if (r10 & 0x220) {
                i9 = (s32)((u32)i9 - 1);
                if (i9 < 0) i9 = cnt4c;
                t40 = Battle_CalculateAbilityTargetPreview(g, wp->f0, obj, arr138[i9], &s60, &s5e, p6, p7, p10 != 0, buf88, 4);
                {
                    s32 a = (p10 != 0);
                    s32 b = (wp->f8 == 2);
                Battle_UpdateAbilityTargetWindowAndCursor(g, obj, arr138[i9], wp->f0, flag30, (u8)(P->h30 / 32), (u8)(P->h34 / 32), p6, p7, p9, b, a, buf88, t40);
                }
                Sound_PlayMenuEffect(6);
                if (Ability_HasBeyondUnitRelocationOperation(wp->f0) == 0) {
                    UiWindow_SetPercentAndValue(s60, s5e);
                }
            }
        }
L3c50:
        if (r10 & 2) {
            if (wp->f8 == 4) {
                Sound_PlayMenuEffect(0xa);
            } else {
                Sound_PlayMenuEffect(4);
                UnitActor_SetPalettePulseEnabledForUnitArray(arr138, cnt44, 0);
                ((Hd *)(g + 0xc000))->p->f(1);
                MapCursor_SetModeForAbility(p11, wp->f0, irq);
                if (irq == 0 || p8 == 0) {
                    Battle_SetUnitWindowSelectionFromUnit(0, 0);
                } else {
                    MapCursor_GetTilePosition(&s5c, &s5a, &s58);
                    ent = UnitActorManager_FindActorCoveringTile(g + 0x1b8 + 0x9c00, (u8)s5c, (u8)s58);
                    if (ent == 0) {
                        Battle_SetUnitWindowSelectionFromUnit(0, 0);
                        Battle_SetUnitSelectionEnabled(flag34);
                    } else {
                        MI_CpuFill8(&s70, 0, 8);
                        s70.b2 = 2;
                        Battle_SetUnitWindowSelection(UnitActor_GetUnit(ent), 1, 0, &s70);
                        Battle_SetUnitSelectionEnabled(flag34);
                    }
                }
                r10 = 0;
                break;
            }
        }
        if (r10 & 1) {
            flag38 = 0;
            if (p10 == 0 && wp->f8 != 4) {
                if (p9 != 0) {
                    v2 = 0;
                } else {
                    v2 = Unit_GetNthWeapon(obj, 0);
                }
                if (Battle_TestAbilityTargetArea(g, obj, v2, wp->f0, (u8)(P->h30 / 32), (u8)(P->h34 / 32), p6, p7, 1, 1, p9, &s6c) == 0) {
                    flag38 = 1;
                }
            }
            if (flag38 == 0) {
                r10 = 1;
            } else {
                r10 = 0;
            }
            if (Battle_UsesAutomaticUnitCommandInput(p11) != 0) r10 = 1;
            if (r10 == 0) {
                Sound_PlayMenuEffect(0xa);
            } else {
                Sound_PlayMenuEffect(1);
                Battle_SetUnitWindowSelectionFromUnit(0, 0);
                UnitActor_SetPalettePulseEnabledForUnitArray(arr138, cnt44, 0);
                *(volatile u8 *)outp = p6;
                outp[1] = p7;
                ((Out2 *)(outp + 2))->f3 = (u8)p10;
                r10 = 1;
                break;
            }
        }
        hd->p->f(1);
    }
    HitRects_Unregister(h3c);
    Battle_UpdateAbilityTargetWindowAndCursor(g, 0, 0, wp->f0, 0, 0, 0, 0, 0, p9, 0, p10 != 0, 0, 0);
    UiWindow_HidePercentAndValue();
    if (r10 == 0) Battle_EnableCursorHeightWindow();
    return r10;
}
