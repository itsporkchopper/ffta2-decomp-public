#include "types.h"

#pragma opt_common_subs off

typedef struct C {
    u8 p0[0xc];
    void (*fn)(s32 a);
} C;

typedef struct S {
    u8 p0[0x18];
    u8 b18, b19;
} S;

typedef struct Q {
    u8 p0[0x14];
    u8 b14;
} Q;

typedef struct P {
    u8 p0[0xc0];
    Q *c0;
} P;

extern s32 Unit_GetBattleSlotProperty(s32 a, s32 b);
extern void MapCursor_SetTilePosition(s32 a, s32 b);
extern void MapCursor_SetMode(s32 a);
extern P *UnitActor_FindByUnit(s32 a, s32 b);
extern s32 Battle_IsTileSearchRequestQueued(Q *q);
extern s32 Battle_GetUnitTileHighlightCode(s32 a);
extern void Battle_HighlightTileSearchResults(Q *q, s32 a, s32 b);
extern void Battle_MoveCameraToUnitAndWait(s32 a, s32 b, s32 c, C *d);
extern s32 Battle_UsesAutomaticUnitCommandInput(s32 a);
extern u8 *Battle_GetContext(void);
extern void Task_WaitForInputOrTimeout(C *c, s32 a, s32 b, s32 d, s32 e);
extern void Sound_PlayMenuEffect(s32 a);
extern void Battle_SetUnitWindowSelectionFromUnit(s32 a, s32 b);
extern void Unit_GetTilePosition(s32 a, u8 *x, u8 *y);
extern void Map_CalculateTilePairViewOffset(s16 *out, s32 a, s32 b, s32 c, s32 d);
extern void Battle_StartFourPointCameraMove(s32 a, s32 b, s32 c);
extern s32 Battle_GetCameraMoveState(void);
extern void Battle_RemoveFirstActionCommand();
extern void UiTextPanel_Show(s32 a, s32 b, s32 c, s32 d);
extern void Battle_SetUnitSelectionEnabled(s32 a);
extern s32 Pad_GetPressed(void);
extern s32 Battle_ApplyTouchConfirmCancel(s32 a);
extern void UiTextPanel_HideGroup(s32 a);
extern void Map_GetCursorTile(u8 *x, u8 *y);
extern s32 Battle_IsTileSearchDestinationAllowed(Q *q, s32 x, s32 y, s32 t);
extern void Map_ClearAllTileHighlightCodes(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Map_SetTileHighlightCode(s32 a, s32 b, s32 c);
extern void Map_SetTileHighlightDrawingEnabled(s32 a);
extern void Battle_RequestFirstCachedOrderUnitPreview();
extern s32 Battle_BuildTileSearchPath(Q *q, u8 *buf, s32 x, s32 y);
extern s32 abs(s32 v);
extern void UnitActor_AnnotateMovementPath(P *p, u8 *buf, s32 x, s32 y, s32 z);
extern void UnitActor_RunMovementWithCameraTracking(s32 a, P *p, u8 *buf, s32 d, C *c);
extern void UnitActor_QueueStateAnimation(s32 a, P *p, s32 b);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *a, s32 b);
extern void UnitActor_SyncTilePlacementFromWorldPosition(P *p);

s32 Battle_RunUnitMovementSelection(s32 a, s32 b, s32 c, s32 d, s32 p5, s32 p6, s32 p7, C *cb)
{
    s32 x0;
    s32 y0;
    struct { u8 c10, c11, y12, x13; s16 v14[3]; u8 buf[0x80]; } w;
    s32 r6;
    s32 r5;
    u8 *py;
    s32 r4;
    s32 t34;
    u8 *px;
    P *p;
    S *s;
    u8 *tb;

    x0 = (u8)Unit_GetBattleSlotProperty(b, 0x2e);
    y0 = (u8)Unit_GetBattleSlotProperty(b, 0x2f);
    MapCursor_SetTilePosition(x0, y0);
    MapCursor_SetMode(4);
    p = UnitActor_FindByUnit(a, b);
w1:
    if (Battle_IsTileSearchRequestQueued(p->c0) != 0) {
        cb->fn(1);
        goto w1;
    }
    t34 = Unit_GetBattleSlotProperty(b, 0x34);
    Battle_HighlightTileSearchResults(p->c0, (u8)Battle_GetUnitTileHighlightCode(b), (u16)t34);
    Battle_MoveCameraToUnitAndWait(a, b, p5, cb);
    if (Battle_UsesAutomaticUnitCommandInput(b) != 0) {
        s = *(S **)(Battle_GetContext() + 0xc92c);
        Task_WaitForInputOrTimeout(cb, 8, 1, 0xa9, 0);
        w.x13 = s->b18;
        w.y12 = s->b19;
        r6 = 1;
        MapCursor_SetTilePosition(w.x13, w.y12);
        Sound_PlayMenuEffect(6);
        Battle_SetUnitWindowSelectionFromUnit(0, 0);
        Unit_GetTilePosition(b, &w.c11, &w.c10);
        Map_CalculateTilePairViewOffset(w.v14, w.c11, w.c10, w.x13, w.y12);
        Battle_StartFourPointCameraMove(w.v14[0], w.v14[1], 0x14);
        r4 = r6;
        goto c2;
w2:
        cb->fn(r4);
c2:
        if (Battle_GetCameraMoveState() != 0) goto w2;
        Task_WaitForInputOrTimeout(cb, 8, 1, 0xa9, 0);
        Battle_GetContext();
        Battle_RemoveFirstActionCommand();
        Sound_PlayMenuEffect(1);
        MapCursor_SetMode(0);
    } else {
        UiTextPanel_Show(0, 3, 0x23de, 0);
        MapCursor_SetMode(1);
        Battle_SetUnitSelectionEnabled(1);
        cb->fn(1);
        r5 = t34;
        r5 &= 0xffff;
        for (;;) {
            r4 = Battle_ApplyTouchConfirmCancel(Pad_GetPressed());
            if (r4 & 2) {
                r6 = 0;
                Sound_PlayMenuEffect(4);
                UiTextPanel_HideGroup(0);
                break;
            }
            if (r4 & 1) {
                Map_GetCursorTile(&w.x13, &w.y12);
                if (Battle_IsTileSearchDestinationAllowed(p->c0, w.x13, w.y12, r5) != 0) {
                    r6 = 1;
                    Sound_PlayMenuEffect(1);
                    UiTextPanel_HideGroup(0);
                    break;
                }
                Sound_PlayMenuEffect(10);
            }
            cb->fn(1);
        }
        Battle_SetUnitSelectionEnabled(0);
    }
    if (r6 != 0) {
        if ((u8)Unit_GetBattleSlotProperty(b, 0x2e) == w.x13 && (u8)Unit_GetBattleSlotProperty(b, 0x2f) == w.y12) {
            r6 = 0;
        } else {
            MI_CpuFill8(w.buf, 0, 0x80);
            Map_ClearAllTileHighlightCodes();
            Map_SetTileHighlightCode(w.x13, w.y12, (u8)Battle_GetUnitTileHighlightCode(b));
            Map_SetTileHighlightDrawingEnabled(1);
            MapCursor_SetMode(0);
            Battle_SetUnitWindowSelectionFromUnit(0, 1);
            Battle_RequestFirstCachedOrderUnitPreview();
            Battle_MoveCameraToUnitAndWait(a, b, p5, cb);
            tb = Battle_GetContext();
            *(s16 *)(tb + 0xc900 + 0x3e) = Battle_BuildTileSearchPath(p->c0, w.buf, w.x13, w.y12) - 1;
            if (p->c0 == 0 || (p->c0 != 0 && p->c0->b14 == 3)) {
                tb = Battle_GetContext();
                r4 = abs(x0 - w.x13);
                *(s16 *)(tb + 0xc900 + 0x3e) = r4 + abs(y0 - w.y12);
            }
            r4 = Unit_GetBattleSlotProperty(b, 0x2e);
            UnitActor_AnnotateMovementPath(p, w.buf, (u8)r4, (u8)Unit_GetBattleSlotProperty(b, 0x2f), 0);
            UnitActor_RunMovementWithCameraTracking(a, p, w.buf, 2, cb);
            UnitActor_QueueStateAnimation(a, p, 0);
w3:
            if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, b) == 0) {
                cb->fn(1);
                goto w3;
            }
            Battle_RequestFirstCachedOrderUnitPreview(cb);
        }
    }
    Map_ClearAllTileHighlightCodes();
    if (Battle_UsesAutomaticUnitCommandInput(b) != 0) UnitActor_SyncTilePlacementFromWorldPosition(p);
    return r6;
}
