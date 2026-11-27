#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
extern s32 Unit_GetProperty(void *, s32);
extern s32 UnitActor_IsVisibleByUnit(void *);
extern s32 EventMessage_IsUnitEligibleForGroup40Message(void *);
extern void EventMessage_StartGroup40UnitMessageTask(void *);
extern s32 EventMessage_IsSharedUnitMessageTaskAbsent(void);
extern s32 Unit_GetDirection(void *);
extern void UnitActor_QueueAnimationByUnit(void *, s32, s32, s32, s32);
extern s32 Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(s32, void *);
extern s32 Unit_GetDataProperty(void *, s32);
extern void Sound_PlayBattleEffect(s32);
extern s32 EfxCommon_CreateAndStartSingleTargetInstance(s32);
extern s32 Stub_ReturnOne(s32);
extern void Efx_RequestHandleRelease(s32);
extern void UnitActor_SetVisibleByUnit(void *, s32);
extern void UnitActor_QueueStateAnimationByUnit(s32, void *, s32);
extern void EfxPool_StartSequenceWithInitialByte(s32, s32);
extern s32 Efx_IsHandleSequenceTagOneActive(s32);
void BattleVisual_RunUnitHideOrEffectSequence(void *p, s32 q, u32 flags, T *t)
{
    s32 k = Unit_GetProperty(p, 2) & 0xff;
    s32 h;
    switch (flags & 0x7f) {
    case 0:
        if (UnitActor_IsVisibleByUnit(p) == 0) return;
        if (EventMessage_IsUnitEligibleForGroup40Message(p) != 0 && (flags & 0x80) == 0 && UnitActor_IsVisibleByUnit(p) != 0) {
            EventMessage_StartGroup40UnitMessageTask(p);
            q = 1;
            goto c1;
b1:
            t->f0c(q);
c1:
            if (EventMessage_IsSharedUnitMessageTaskAbsent() == 0) goto b1;
        }
        UnitActor_QueueAnimationByUnit(p, 0x13, Unit_GetDirection(p), 2, 0);
        q = 1;
        do {
            t->f0c(q);
        } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x9db8, p) == 0);
        Sound_PlayBattleEffect(Unit_GetDataProperty(p, 0x7d));
        h = EfxCommon_CreateAndStartSingleTargetInstance(k);
        k = 1;
        do {
            t->f0c(k);
        } while (Stub_ReturnOne(h) == 0);
        t->f0c(0x1e);
        Efx_RequestHandleRelease(h);
        UnitActor_SetVisibleByUnit(p, 0);
        return;
    case 1:
        flags = 1;
        goto c2;
b2:
        t->f0c(flags);
c2:
        if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x9db8, p) == 0) goto b2;
        UnitActor_QueueStateAnimationByUnit(Battle_GetContext() + 0x9db8, p, 0);
        flags = 1;
        goto c3;
b3:
        t->f0c(flags);
c3:
        if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x9db8, p) == 0) goto b3;
        Sound_PlayBattleEffect(Unit_GetDataProperty(p, 0x7d));
        EfxPool_StartSequenceWithInitialByte(q, k);
        k = 1;
        goto c4;
b4:
        t->f0c(k);
c4:
        if (Efx_IsHandleSequenceTagOneActive(q) != 0) goto b4;
        return;
    default:
        return;
    }
}
