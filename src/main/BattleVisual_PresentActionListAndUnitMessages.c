#pragma opt_common_subs off
#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct { u8 pad[0xc90c]; T *f90c; } S;
typedef struct { u8 pad[0x10]; u32 f10; u8 pad2[0x8]; u16 f1c; } A;
typedef struct { u8 pad[0x12]; u16 lo : 3; u16 t : 5; u16 hi : 8; u8 pad3[0x24]; u32 f38; } Q;
extern Q *Battle_GetActionResultList(void *);
extern u32 Battle_GetActionNotificationList(void *);
extern void BattleVisual_BeginPresentationContext(S *, u32, T *);
extern void Unit_GetTilePosition(u32, u8 *, u8 *);
extern s32 Dir_FromDelta(s32, s32);
extern void UnitActor_QueueTurnByUnit(u32, s32, s32);
extern s32 Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, u32);
extern void UnitActor_QueueAnimationByUnit(u32, s32, s32, s32, s32);
extern void Unit_SetBattleDirectionIfAllowed(u32, s32);
extern void BattleVisual_RunActionListPresentations(S *, void *);
extern void Battle_RefreshUnitDerivedProperties(void);
extern void BattleVisual_EndPresentationContext(S *, T *, u32, u32, u32);
extern void BattleMapObject_RefreshAuxPlayback(void *);
extern void UnitActorManager_QueueMarkedActorFadeIns(void *);
extern s32 EventMessage_IsUnitEligibleForGroup51MessageThunk(u32, u32);
extern void EventMessage_StartActionListGroup51UnitMessageTask(u32, u32);
extern s32 EventMessage_IsUnitMessageTaskAbsent(void);
extern void BattleVisual_RunMessageAndUnitSummaryList(u32, T *);
void BattleVisual_PresentActionListAndUnitMessages(S *s, A *a, u32 c, u32 d)
{
    Q *q;
    s32 ang;
    u8 x0, y0, x1, y1;
    Battle_GetActionResultList(a);
    BattleVisual_BeginPresentationContext(s, a->f1c, s->f90c);
    if (a->f10 != 0) {
        q = Battle_GetActionResultList(a);
        if (q != 0) {
            Unit_GetTilePosition(q->f38, &x0, &y0);
            Unit_GetTilePosition(a->f10, &x1, &y1);
            ang = Dir_FromDelta((s8)(x0 - x1), (s8)(y0 - y1));
            UnitActor_QueueTurnByUnit(a->f10, ang, 4);
            goto c1;
b1:
            s->f90c->f0c(1);
c1:
            if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, a->f10) == 0) goto b1;
            UnitActor_QueueAnimationByUnit(a->f10, 7, ang, 0, 0);
            goto c2;
b2:
            s->f90c->f0c(1);
c2:
            if (UnitActor_IsQueueEmptyByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, a->f10) == 0) goto b2;
            Unit_SetBattleDirectionIfAllowed(a->f10, ang);
            s->f90c->f0c(4);
        }
    }
    BattleVisual_RunActionListPresentations(s, a);
    Battle_RefreshUnitDerivedProperties();
    BattleVisual_EndPresentationContext(s, s->f90c, c, d, 0);
    BattleMapObject_RefreshAuxPlayback((u8 *)s + 0x328 + 0xc400);
    UnitActorManager_QueueMarkedActorFadeIns((u8 *)s + 0x1b8 + 0x9c00);
    q = Battle_GetActionResultList(a);
    if (q != 0) {
        u32 t = q->t;
        if (t != 0 && t != 0xc) {
            if (EventMessage_IsUnitEligibleForGroup51MessageThunk(q->f38, (u8)t) != 0) {
                EventMessage_StartActionListGroup51UnitMessageTask(q->f38, (u8)q->t);
                goto c3;
b3:
                ((S *)Battle_GetContext())->f90c->f0c(1);
c3:
                if (EventMessage_IsUnitMessageTaskAbsent() == 0) goto b3;
            }
        }
    }
    BattleVisual_RunMessageAndUnitSummaryList(Battle_GetActionNotificationList(a), s->f90c);
}
