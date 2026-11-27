#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32); } T;
typedef struct { u8 pad[0xc000 + 0x90c]; T *f90c; } S;
typedef struct { u8 pad[0x30]; u16 f30; u16 f32; u8 f34; u8 pad2[3]; void *f38; } A;
extern void BattleVisual_QueueIndicatorAboveUnit(void *, s32);
extern void UnitActor_QueueAnimationByUnit(void *, s32, s32, s32, s32);
extern s32 Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(s32, void *);
extern void Sound_PlayBattleEffect(s32);
extern void BattleVisual_QueueActionValueIndicatorAndWait(S *, A *);
extern s32 Efx_RequestReactionPresentationResource(s32);
extern s32 Efx_RequestMagicResource(s32, s32);
extern void UnitActor_LockAlphaFactorByUnit(void *);
extern void UnitActor_UnlockAlphaFactorByUnit(void *);
extern void Efx_WaitForHandleReadyOrAbsent(s32, void *);
extern s32 Unit_GetProperty(void *, s32);
extern void EfxPool_CreateInstanceWithUnitSlot(s32, s32);
extern s32 UnitActor_FindByUnit(s32, void *);
extern void UnitActor_SetHideMark(s32, s32);
extern void Efx_RequestHandleRelease(s32);
extern void Efx_WaitForHandleFinishedOrAbsent(s32, void *);
void BattleVisual_RunReactionAbilityPresentation(S *s, A *a)
{
    s32 v;
    s32 r4;
    switch (a->f30) {
    case 0x336: case 0x337: case 0x338: case 0x348:
        switch (a->f30) {
        case 0x336: v = 0x11; break;
        case 0x337: v = 0x23; break;
        case 0x338: v = 0x17; break;
        case 0x348: v = 0x46; break;
        }
        BattleVisual_QueueIndicatorAboveUnit(a->f38, v);
        return;
    case 0x344: case 0x346: case 0x34a: case 0x34c:
        if (a->f30 == 0x34a) {
            UnitActor_QueueAnimationByUnit(a->f38, 0x19, a->f34, 2, 0);
            do {
                s->f90c->f0c(1);
            } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x9db8, a->f38) == 0);
        }
        Sound_PlayBattleEffect(0x50);
        BattleVisual_QueueActionValueIndicatorAndWait(s, a);
        return;
    case 0x341: case 0x343: case 0x34b:
        switch (a->f30) {
        case 0x341:
            r4 = Efx_RequestReactionPresentationResource(0);
            UnitActor_QueueAnimationByUnit(a->f38, a->f32, a->f34, 2, 0);
            break;
        case 0x343:
            r4 = Efx_RequestReactionPresentationResource(1);
            UnitActor_QueueAnimationByUnit(a->f38, a->f32, a->f34, 2, 0);
            UnitActor_LockAlphaFactorByUnit(a->f38);
            break;
        case 0x34b:
            r4 = Efx_RequestReactionPresentationResource(2);
            UnitActor_QueueAnimationByUnit(a->f38, a->f32, a->f34, 2, 0);
            UnitActor_LockAlphaFactorByUnit(a->f38);
            break;
        case 0x344:
            r4 = Efx_RequestMagicResource(0x50, 1);
            UnitActor_QueueAnimationByUnit(a->f38, a->f32, a->f34, 2, 0);
            break;
        }
        Efx_WaitForHandleReadyOrAbsent(r4, s->f90c);
        EfxPool_CreateInstanceWithUnitSlot(r4, Unit_GetProperty(a->f38, 2) & 0xff);
        if (a->f30 == 0x34b) {
            s->f90c->f0c(0x82);
            BattleVisual_QueueIndicatorAboveUnit(a->f38, 0x1b);
            s->f90c->f0c(0x82);
            UnitActor_SetHideMark(UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a->f38), 1);
            Efx_RequestHandleRelease(r4);
            UnitActor_UnlockAlphaFactorByUnit(a->f38);
        } else {
            Efx_WaitForHandleFinishedOrAbsent(r4, s->f90c);
        }
        do {
            s->f90c->f0c(1);
        } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x9db8, a->f38) == 0);
        switch (a->f30) {
        case 0x344:
        case 0x34a:
            Sound_PlayBattleEffect(0x50);
            BattleVisual_QueueActionValueIndicatorAndWait(s, a);
            break;
        case 0x343:
            BattleVisual_QueueIndicatorAboveUnit(a->f38, 0x13);
            break;
        case 0x341:
            BattleVisual_QueueIndicatorAboveUnit(a->f38, 0x12);
            break;
        case 0x342:
        case 0x345: case 0x346: case 0x347: case 0x348: case 0x349:
            break;
        }
        return;
    default:
        return;
    }
}
