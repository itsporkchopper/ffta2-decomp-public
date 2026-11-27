#include "types.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct { u8 pad0[0x9db8]; u8 f9db8[8]; u8 pad[0xc000 + 0x90c - 0x9dc0]; T *f90c; } S;
typedef struct { u8 pad[0x10]; void *f10; u32 pad3; u16 f18; u8 pad2; u8 lo : 7; u8 hi : 1; u16 f1c; } N;
typedef struct { u8 pad[0xf4]; u8 f4; } Q;
extern void DropItemRenderer_Init(void *);
extern s32 Efx_RequestUnitHideSequenceResource(void);
extern void Efx_WaitForHandleReadyOrAbsent(s32, void *);
extern void EfxPool_CreateInstanceFromHandle(s32);
extern N *Battle_GetPrimaryActionUnitList(void *);
extern N *Battle_GetNextActionUnitEntry(void *, N *);
extern s32 Unit_GetProperty(void *, s32);
extern s32 Battle_GetContext(void);
extern Q *UnitActor_FindByUnit(s32, void *);
extern s32 UnitActor_IsVisible(void);
extern void UnitActor_GetRenderPositionByUnit(void *, void *);
extern void Battle_StartFourPointCameraMove(s32, s32, s32);
extern s32 Battle_GetCameraMoveState(void);
extern void BattleVisual_RunUnitHideOrEffectSequence(void *, s32, s32, void *);
extern s32 UnitActor_IsVisibleByUnit(void *);
extern s32 UnitActor_GetAlphaByUnit(void *);
extern void UnitActor_QueueFadeByUnit(void *, s32, s32);
extern s32 UnitActor_IsQueueEmptyByUnit(s32, void *);
extern s32 DropItemRenderer_IsLoadFinished(void *);
extern void Unit_GetTilePosition(void *, void *, void *);
extern s32 DropItemRenderer_SpawnBounceAtTile(void *, s32, s32);
extern void Efx_RequestHandleReleaseThunk(s32);
extern s32 DropItemRenderer_HasInstances(void *);
extern void DropItemRenderer_Destroy(void *);
static inline BOOL hasf(void *p) { return (Unit_GetProperty(p, 8) & 0x400) != 0; }
void BattleVisual_RunUnitHideAndDropEffects(S *s, void *list, void *unused, s32 flag)
{
    struct { u8 b0; u8 b1; s16 x; s16 y; s16 pad; u8 obj[0xf0]; } w;
    s32 k;
    N *n;
    s32 sel;
    u32 f;
    DropItemRenderer_Init(w.obj);
    k = Efx_RequestUnitHideSequenceResource();
    Efx_WaitForHandleReadyOrAbsent(k, s->f90c);
    EfxPool_CreateInstanceFromHandle(k);
    n = Battle_GetPrimaryActionUnitList(list);
    goto next;
top:
    sel = 0;
    Unit_GetProperty(n->f10, 2);
    {
        Q *q = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, n->f10);
        if (q != 0) {
            if (UnitActor_IsVisible() == 0) sel = 1;
        }
    }
    if (flag == 0) {
        if (n->hi == 0 && hasf(n->f10)) goto adv;
    } else {
        if (n->hi != 0) goto adv;
        if (!hasf(n->f10)) goto adv;
    }
    if ((n->f18 & 0x7f) != 2 && sel == 0) {
        UnitActor_GetRenderPositionByUnit(n->f10, &w.x);
        Battle_StartFourPointCameraMove(w.x - 0x80, w.y - 0x78, 0x10);
        goto c1;
b1:
        s->f90c->f0c(1);
c1:
        if (Battle_GetCameraMoveState() != 0) goto b1;
    }
    f = n->f18;
    switch (f & 0x7f) {
    case 0:
        BattleVisual_RunUnitHideOrEffectSequence(n->f10, k, f | (sel != 0 ? 0x80 : 0), s->f90c);
        break;
    case 1:
        BattleVisual_RunUnitHideOrEffectSequence(n->f10, k, f | (sel != 0 ? 0x80 : 0), s->f90c);
        break;
    case 2: {
        Q *q = UnitActor_FindByUnit((s32)s->f9db8, n->f10);
        if (q != 0) {
            q->f4 |= 1;
            if (UnitActor_IsVisibleByUnit(n->f10) != 0 && UnitActor_GetAlphaByUnit(n->f10) != 0) {
                UnitActor_QueueFadeByUnit(n->f10, 0x10, 1);
                goto c2;
b2:
                s->f90c->f0c(1);
c2:
                if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x9db8, n->f10) == 0) goto b2;
            }
        }
        break;
    }
    }
    if (n->f1c == 0) goto adv;
    goto c3;
b3:
    s->f90c->f0c(1);
c3:
    if (DropItemRenderer_IsLoadFinished(w.obj) == 0) goto b3;
    Unit_GetTilePosition(n->f10, &w.b1, &w.b0);
    goto c4;
b4:
    s->f90c->f0c(1);
c4:
    if (DropItemRenderer_SpawnBounceAtTile(w.obj, w.b1, w.b0) == 0) goto b4;
adv:
    n = Battle_GetNextActionUnitEntry(list, n);
next:
    if (n != 0) goto top;
    Efx_RequestHandleReleaseThunk(k);
    goto c5;
b5:
    s->f90c->f0c(1);
c5:
    if (DropItemRenderer_IsLoadFinished(w.obj) == 0) goto b5;
    goto c6;
b6:
    s->f90c->f0c(1);
c6:
    if (DropItemRenderer_HasInstances(w.obj) != 0) goto b6;
    DropItemRenderer_Destroy(w.obj);
    return;
}
