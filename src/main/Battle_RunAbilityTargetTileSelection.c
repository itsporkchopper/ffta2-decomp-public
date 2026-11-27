#include "types.h"
#pragma opt_common_subs off

extern u32 Unit_GetNthWeapon(u32 a, u32 b);
extern u32 Battle_RefreshAbilityTargetHighlights(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i);
extern u32 Battle_UsesAutomaticUnitCommandInput(u32 a);
extern void MapCursor_GetTilePosition(s16 *a, s16 *b, s16 *c);
extern void MapCursor_SetTilePosition(u32 a, u32 b);
extern void Sound_PlayMenuEffect(u32 a);
extern void Task_WaitForInputOrTimeout(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern u16 Pad_GetPressed(void);
extern u32 Battle_ApplyTouchConfirmCancel(u32);
extern void UiTextPanel_HideGroup(u32 a);
extern void Map_ClearAllTileHighlightCodes(void);
extern void Map_SetTileHighlightDrawingEnabled(u32 a);
extern u32 Battle_TestAbilityTargetArea(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 *l);
extern u32 Battle_RunAbilityTargetSelectionByType(u32 a, u32 b, u32 c, u32 d, u32 *e, u32 s, u32 f, u32 g, u32 h, u32 i, u32 j, u32 l, u32 k);


typedef struct { u8 pad[0x30]; s16 x; s16 pad2; s16 y; } P;
typedef struct { u8 pad[0x18]; u8 b18; u8 b19; } Q;
typedef struct { u8 pad[0x90c]; struct { u32 p[3]; void (*f)(u32); } *t; u8 pad2[0x1c]; Q *q; } W;

u32 Battle_RunAbilityTargetTileSelection(u32 a, u8 *b, u32 c, P *d, u32 *e, u32 s, u32 t)
{
    u8 x4;
    u8 x5;
    u32 k;
    u32 ok;
    Q *q;
    u8 *w;
    s16 v36;
    s16 v34;
    s16 v32;
    s16 v30;
    s16 v2e;
    s16 v2c;
    u32 v38;

top:
    if (Battle_RefreshAbilityTargetHighlights((u32)b, c, Unit_GetNthWeapon(c, 0), (u16)*e, (u8)(d->x / 32), (u8)(d->y / 32), 0, 0, 0) == 0) return 0;
    if (Battle_UsesAutomaticUnitCommandInput(t) != 0) {
        q = ((W *)(b + 0xc000))->q;
        MapCursor_GetTilePosition(&v36, &v34, &v32);
        { u32 qx = q->b18;
        if (!(qx == v36 && q->b19 == v32)) {
            MapCursor_SetTilePosition(qx, q->b19);
            Sound_PlayMenuEffect(6);
        }
        }
        x4 = q->b18;
        x5 = q->b19;
        Task_WaitForInputOrTimeout(*(u32 *)(b + 0xc000 + 0x90c), 8, 1, 0xa9, 0);
    } else {
        UiTextPanel_Show(0, 3, 0x23de, 0);
    }
    w = b + 0xc000;
mid:
    if (Battle_UsesAutomaticUnitCommandInput(t) != 0) {
        k = 1;
    } else {
        k = Pad_GetPressed();
        k = Battle_ApplyTouchConfirmCancel(k);
    }
    if (k & 2) {
        Sound_PlayMenuEffect(4);
        UiTextPanel_HideGroup(0);
        Map_ClearAllTileHighlightCodes();
        Map_SetTileHighlightDrawingEnabled(0);
        return 0;
    }
    if (k & 1) {
        if (Battle_UsesAutomaticUnitCommandInput(t) == 0) {
            MapCursor_GetTilePosition(&v30, &v2e, &v2c);
            x4 = v30;
            x5 = v2c;
        }
        ok = Battle_TestAbilityTargetArea((u32)b, c, Unit_GetNthWeapon(c, 0), (u16)*e, (u8)(d->x / 32), (u8)(d->y / 32), x4, x5, 0, 0, 0, &v38);
        if (Battle_UsesAutomaticUnitCommandInput(t) != 0) ok = 1;
        if (ok == 0) {
            Sound_PlayMenuEffect(10);
            goto l10;
        }
        Sound_PlayMenuEffect(1);
        UiTextPanel_HideGroup(0);
        if (Battle_RunAbilityTargetSelectionByType(a, (u32)b, c, (u32)d, e, s, x4, x5, 1, 0, v38, 0, t) != 0) return 1;
        ((W *)(b + 0xc000))->t->f(1);
        goto top;
    }
l10:
    ((W *)w)->t->f(1);
    goto mid;
}
