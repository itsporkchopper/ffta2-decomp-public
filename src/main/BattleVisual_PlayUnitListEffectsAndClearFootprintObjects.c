#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct { u8 pad[0x10]; void *f10; u32 pad3; u16 f18; } N;
typedef struct {
    u8 f00; u8 pad[3]; u8 *f04; s32 f08; void *f0c; void *f10; N *f14; void *f18; N *f1c; u8 f20; u8 f21; u8 pad2[2]; u8 f24[12];
} O;
typedef struct { u8 b0; u8 b1; u8 b2; u8 pr[0x15]; O o; } W;
extern void Obj_RunDismissibleMessagePrompt(s32, s32);
extern N *Battle_GetPrimaryActionUnitList(void *);
extern N *Battle_GetNextActionUnitEntry(void *, N *);
extern s32 Unit_GetProperty(void *, s32);
extern void Unit_GetTilePosition(void *, void *, void *);
extern void BattleMapObject_NormalizeAuxPlaybackSelectorThunk(s32);
extern s32 EfxAux_GetIndexedMagicResourceId(void);
extern s32 Efx_RequestMagicResource(s32, s32);
extern void Efx_WaitForHandleReadyOrAbsent(s32, void *);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Unit_GetDirection(void *);
extern void EfxPool_ApplyDirectionFlags(void *, s32);
extern void EfxPool_CreateInstance(void *);
extern s32 Efx_IsHandleFinishedOrAbsent(s32);
extern s32 Battle_GetContext(void);
extern s32 UnitActor_AreAllQueuesEmpty(s32);
extern s32 UnitActor_IsQueueEmptyByUnit(s32, void *);
extern s32 BattleVisual_IsActiveDisplayListEmptyOrAbsent(void);
extern s32 Unit_GetFootprintTiles(void *, void *, s32, s32);
extern s32 BattleMapObject_FindFirstEntryAtTile(void *, s32, s32);
extern void BattleMapObject_UnlinkEntry(void *, s32);
extern void BattleMapObject_TryClearTileData(void);
extern void BattleVisual_ApplyUnitVisualStateSequence(void);
void BattleVisual_PlayUnitListEffectsAndClearFootprintObjects(u8 *s, void *list, T *t)
{
    W w;
    s32 v;
    s32 z;
    u8 *p1;
    u8 *p0;
    N *n;
    s32 cnt;
    s32 k;
    s32 h;
    s32 r;
    z = 0;
    Obj_RunDismissibleMessagePrompt(0x90e3, -1);
    n = Battle_GetPrimaryActionUnitList(list);
    goto c0;
b0:
    w.b2 = Unit_GetProperty(n->f10, 2);
    Unit_GetTilePosition(n->f10, &w.b1, &w.b0);
    BattleMapObject_NormalizeAuxPlaybackSelectorThunk((u8)n->f18);
    h = Efx_RequestMagicResource(EfxAux_GetIndexedMagicResourceId(), 1);
    Efx_WaitForHandleReadyOrAbsent(h, t);
    MI_CpuFill8(&w.o, 0, 0x30);
    w.o.f08 = 1;
    w.o.f00 = w.b2;
    w.o.f04 = &w.b2;
    w.o.f0c = (void *)h;
    w.o.f14 = n;
    w.o.f20 = w.b1;
    w.o.f1c = n;
    w.o.f10 = (void *)BattleVisual_ApplyUnitVisualStateSequence;
    w.o.f21 = w.b0;
    w.o.f18 = (void *)BattleVisual_ApplyUnitVisualStateSequence;
    EfxPool_ApplyDirectionFlags(w.o.f24, Unit_GetDirection(n->f10));
    EfxPool_CreateInstance(&w.o);
l1:
    t->f0c(1);
    if (Efx_IsHandleFinishedOrAbsent(h) == 0) goto l1;
    if (Battle_GetContext() == 0) {
        v = 1;
    } else {
        v = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x9db8);
    }
    if (v == 0) goto l1;
l2:
    t->f0c(1);
    if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x9db8, n->f10) == 0) goto l2;
    if (BattleVisual_IsActiveDisplayListEmptyOrAbsent() == 0) goto l2;
    n = Battle_GetNextActionUnitEntry(list, n);
c0:
    if (n != 0) goto b0;
    n = Battle_GetPrimaryActionUnitList(list);
    goto c1;
b1:
    cnt = Unit_GetFootprintTiles(w.pr, n->f10, 0xff, 0xff);
    p0 = w.pr; p1 = w.pr + 1;
    k = z;
    goto c2;
b2:
    r = BattleMapObject_FindFirstEntryAtTile(s + 0x328 + 0xc400, p0[k * 2], p1[k * 2]);
    goto c3;
b3:
    BattleMapObject_UnlinkEntry(s + 0x328 + 0xc400, r);
    BattleMapObject_TryClearTileData();
    r = BattleMapObject_FindFirstEntryAtTile(s + 0x328 + 0xc400, p0[k * 2], p1[k * 2]);
c3:
    if (r != 0) goto b3;
    k++;
c2:
    if (k < cnt) goto b2;
    n = Battle_GetNextActionUnitEntry(list, n);
c1:
    if (n != 0) goto b1;
}
