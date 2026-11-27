#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct { u32 f0, f4, f8; void (*yield)(u32); } TaskYieldAccess;
typedef struct { u8 pad[0xc90c]; TaskYieldAccess *task; } ActionPresentationContextAccess;
typedef struct { u8 pad[0x10]; u8 b10, b11; u16 p12 : 3; u16 v12 : 5; u16 r12 : 8; u8 pad14[0xc]; u32 f20; u8 pad24[8]; u16 h2c; u16 itemId; u8 pad30[4]; u8 b34, b35; u16 overrideAbilityId; u32 unit; } ActionInputAccess;
typedef struct {
    u8 pad0[3]; u8 b3; u16 h4; u8 b6, b7, b8, b9, ba, bb; u8 pad_c[10];
    u8 p16_0 : 1; u8 p16_1 : 1; u8 p16_2 : 1; u8 p16_3 : 1; u8 p16_4 : 1; u8 p16_5 : 1; u8 p16_6 : 1; u8 p16_7 : 1;
} ActionVisualDefinitionAccess;
typedef struct { u8 pad[2]; u16 h2; } ActionSoundGateAccess;
typedef struct { u32 effectHandle; u16 animationId; u16 h6; u32 scriptVm; u32 itemEffectCount; } ActionVisualResourcesAccess;
typedef struct { u8 pad[8]; u32 userData; } TaskUserDataAccess;
typedef struct {
    u32 f0, f4, f8, fc, unit, renderSourceUnit;
    u8 pad[3];
    u8 p1b_0 : 1; u8 p1b_1 : 1; u8 p1b_2 : 1; u8 p1b_3 : 1; u8 p1b_4 : 1; u8 p1b_5 : 1; u8 p1b_6 : 1; u8 p1b_7 : 1;
} Nd;
typedef struct {
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1;
} ActionVisualFlagsAccess;
typedef struct {
    u32 renderCopies, trackedEffects;
    ActionVisualResourcesAccess *resources; ActionInputAccess *actionContext; u32 f10; ActionPresentationContextAccess *battleContext; u32 f18; u32 pendingEffectHandle;
    u16 itemId; u8 stepIndex; u8 p23; s16 unitStepAttemptCount; u8 p26[2];
    ActionVisualFlagsAccess f28; u8 pad2c[0];
} UnitActionStepStateAccess;
typedef struct { UnitActionStepStateAccess *unitStepState; u8 *unitSlots; s32 unitCount; u32 task; } UnitActionStepsAccess;
typedef struct {
    u16 b0 : 1; u16 b1 : 1; u16 b2 : 1; u16 b3 : 1; u16 b4 : 1; u16 b5 : 1; u16 b6 : 1; u16 b7 : 1;
    u16 b8 : 1; u16 b9 : 1; u16 b10 : 1; u16 b11 : 1; u16 b12 : 1;
} ActionCueFlagsAccess;
typedef struct {
    u32 actionContext, scriptTask; u32 parentTask; ActionInputAccess *scriptActionContext; u8 b10; u8 p11; struct { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 effectRequestSubmitted : 1; u8 b5 : 1; u8 actionAnimationHandled : 1; u8 b7 : 1; } b12; u8 p13[0x101];
    u32 effectHandle; u8 p118[2]; ActionCueFlagsAccess f11a; u32 itemEffectTable; u8 p120[0xfc]; u32 preparedResources; UnitActionStepStateAccess *unitStepState; u32 scriptTaskPending;
} ActionScriptStateAccess;
typedef struct { u8 unitSlot; u8 p[3]; u8 *unitSlots; s32 unitCount; u32 effectHandle; void *fnA; UnitActionStepStateAccess *callbackContextA; void *fnB; UnitActionStepStateAccess *callbackContextB; u8 b10, b11; u8 p2[2]; u32 fl70; u32 mask; u8 pad[4]; } ActionEffectRequestAccess;

extern u32 AbilityEntry_GetData(u32 a);
extern void EfxElement_SetSceneOffsetScale(u32 a);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 BattleVisual_GetEffectiveAbilityId(ActionInputAccess *w);
extern void BattleVisual_CreateActorRenderCopies(UnitActionStepStateAccess *q, ActionInputAccess *w);
extern void EfxElement_SetOamSpriteDrawingSuppressed(u32 a);
extern void BattleEffect_SetActorPaletteTransfersSuppressed(u32 a);
extern void *Task_Create(u32 a, void *f, u32 b, u32 c);
extern void Task_Pause(TaskYieldAccess *v);
extern ActionVisualDefinitionAccess *SystemData_GetAbilityVisualEntry(u32 a);
extern s32 Unit_IsType85(u32 a);
extern void EfxPool_ApplyDirectionFlags(u32 *out, u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern Nd *func_0207b998(ActionInputAccess *w);
extern Nd *func_0207b9a0(ActionInputAccess *w, Nd *n);
extern void BattleVisual_PresentUnitActionStep(UnitActionStepStateAccess *q, u32 b, u32 c, u32 d);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *a, u32 b);
extern u32 UnitActor_FindByUnit(u8 *a, u32 b);
extern void UnitActor_SetAnimationLayerVisible(u32 a, u32 b, u32 c, u32 d);
extern void UnitActor_QueueAnimationByUnit(u32 a, u32 b, u32 c, u32 d, u32 e);
extern s32 ItemData_IsTypeNineteenOrTwenty(u32 a);
extern s32 ItemData_IsTypeFifteenOrSixteen(u32 a);
extern s32 ItemData_IsTypeSeventeen(u32 a);
extern s32 func_02048a3c(u32 a);
extern s32 func_02048c64(u32 a, u32 b);
extern void Sound_PlayBattleEffect(u32 a);
extern void UnitActor_SetAnimationPaused(u32 a, u32 b);
extern u32 BattleVisual_BuildFlaggedActionUnitMask(ActionInputAccess *w);
extern void EfxPool_CreateInstance(ActionEffectRequestAccess *e);
extern u32 UnitActor_CollectFirstLayerAnimationEvents(u8 *buf, u32 a);
extern s32 Array_ContainsS16(u8 *buf, u32 r6, u32 n);
extern Nd *BattleVisual_FindItemEffectResourceEntry(u32 a, u32 *b);
extern u32 ItemData_GetRecord(u32 a);
extern u32 BattleVisual_SelectItemEffectSequenceIndex(u32 a);
extern void EfxPool_StartMappedSequenceWithInitialData(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern s32 BattleVisual_FirstUnitResultHasMultiplePresentationSteps(ActionInputAccess *w);
extern s32 BattleVisual_IsItemEffectSequenceWaitComplete(u32 *a);
extern s32 UnitActor_IsBelowFlaggedTileSurfaceByUnit(u32 a);
extern void Unit_GetTilePosition(u32 a, u8 *b, u8 *c);
extern s32 func_02065d80(u32 a);
extern void UnitActorManager_QueueFrameSequenceAtTile(u8 *s, u32 a, u32 b, u32 c, u32 d);
extern s32 UnitActor_IsAnimationFinished(u32 a);
extern s32 UnitActor_IsAnimationPaused(u32 a);
extern void UnitActor_UpdateItemVisual(u32 a, u32 b, u32 c, u32 d);
extern void Efx_WaitForHandleFinishedOrAbsent(u32 a, TaskYieldAccess *b);
extern s32 UnitActor_AreAllQueuesEmpty(u8 *a);
extern s32 Efx_IsHandleSequenceActive(u32 a, u32 b);
extern void Efx_RequestHandleRelease(u32 a);
extern void UnitActor_QueueAllAnimationWaits(u8 *a);
extern void BattleVisual_ClearActorRenderCopies(UnitActionStepStateAccess *q);
extern s32 BattleVisual_AreTrackedUnitEffectsFinishedOrAbsent(UnitActionStepStateAccess *q);
extern void BattleVisual_ClearTrackedUnitEffects(UnitActionStepStateAccess *q);
extern void BattleScript_DispatchActionVisualNative(void);
extern void BattleVisual_RunActionScriptTask(void);
extern void BattleVisual_RunArrowCurveTask(void);
extern void BattleVisual_RunUnitArrowCurveTask(void);
extern void BattleVisual_RunUnitActionStepsTask(void);
extern struct { u8 b0, b1; u8 b2 : 1; } data_02128340;

static inline s32 ltff(ActionVisualResourcesAccess *a) { return (s32)(a->animationId < 0xff); }
#define YIELD(n) (battleContext->task->yield(n))
#define OTHER ((u8 *)battleContext + 0x1b8 + 0x9c00)
#define WAITLOOP(x, LB, LC) goto LC; LB: YIELD(1); LC: if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, (x)) == 0) goto LB

#define UNPACK(yy) \
    fA = (u8)(yy).f11a.b7; fB = (u8)(yy).f11a.b0; fC = (u8)(yy).f11a.b1; fD = (u8)(yy).f11a.b2; \
    fE = (u8)(yy).f11a.b3; fF = (u8)(yy).f11a.b4; fG = (u8)(yy).f11a.b5; fH = (u8)(yy).f11a.b6; \
    fI = (u8)(yy).f11a.b9; fJ = (u8)(yy).f11a.b10; fK = (u8)(yy).f11a.b11; fL = (u8)(yy).f11a.b8

#define BLOCKX(N) \
    if (actionContext->unit != 0 && ltff(resources)) { \
        if (actionContext->b35 == 1) { \
            UnitActor_SetAnimationLayerVisible(actor, resources->animationId, 1, 1); \
            UnitActor_SetAnimationLayerVisible(actor, resources->animationId, 2, 0); \
        } \
        if (actionContext->b35 != 7 && actionContext->b35 != 8) { \
            if (actionContext->v12 == 0 || actionContext->v12 > 4) { \
                WAITLOOP(actionContext->unit, wa##N, wb##N); \
                UnitActor_QueueAnimationByUnit(actionContext->unit, resources->animationId, actionContext->b34, (u8)(((unitStepState.f28.b1 && unitStepState.itemId != 0) ? 0x40 : 0) | 2), 0); \
                if (actionContext->v12 == 0 && unitStepState.f28.b1 && ItemData_IsTypeNineteenOrTwenty(unitStepState.itemId) != 0 && soundGateRecord->h2 != 0xfffb) Sound_PlayBattleEffect(0x4c); \
                WAITLOOP(actionContext->unit, wc##N, wd##N); \
                UnitActor_SetAnimationPaused(actor, 0); \
            } \
        } \
        scriptState.b12.actionAnimationHandled = 1; \
    }

#define EBLOCK(ee) \
    MI_CpuFill8(&(ee), 0, 0x30); \
    (ee).unitSlots = unitSlots; \
    (ee).unitSlot = effectUnitSlot; \
    (ee).unitCount = unitCount; \
    (ee).effectHandle = resources->effectHandle; \
    (ee).fnA = BattleVisual_PresentUnitActionStep; \
    (ee).callbackContextA = &unitStepState; \
    (ee).fnB = BattleVisual_PresentUnitActionStep; \
    (ee).callbackContextB = &unitStepState; \
    (ee).b10 = actionContext->b10; \
    (ee).b11 = actionContext->b11; \
    (ee).fl70 = fl70; \
    (ee).mask = BattleVisual_BuildFlaggedActionUnitMask(actionContext); \
    EfxPool_CreateInstance(&(ee)); \
    scriptState.b12.effectRequestSubmitted = 1

void BattleVisual_RunActionAnimationEffects(ActionPresentationContextAccess *battleContext, ActionInputAccess *actionContext, ActionVisualResourcesAccess *resources)
{
    ActionSoundGateAccess *soundGateRecord;
    u32 abilityId;
    u8 actionUnitSlot;
    u8 effectUnitSlot;
    s32 unitCount;
    u8 fB;
    u8 fC;
    u8 fD;
    u8 fE;
    u8 fF;
    u8 fG;
    u8 fH;
    u8 fA;
    u8 fL;
    u8 fI;
    u8 fJ;
    u8 fK;
    u8 fM;
    u32 sp20;
    u32 soundCueCount;
    u8 hasActionAnimationId;
    u32 pendingCurveTask;
    u32 processUnitSteps;
    u32 itemSoundHandled;
    u32 sp08;
    ActionScriptStateAccess scriptState;
    UnitActionStepStateAccess unitStepState;
    UnitActionStepsAccess unitSteps;
    u8 unitSlots[0x14];
    u8 buf104[0x20];
    ActionEffectRequestAccess initialEffectRequest;
    ActionEffectRequestAccess cueEffectRequest;
    ActionEffectRequestAccess finalEffectRequest;
    u32 fl70;
    u8 pr[4];
    ActionVisualDefinitionAccess *visualDefinition;
    Nd *unitLink, *firstLink;
    u32 actor, cueCount, r10;
    Nd *itemEffectEntry;

    unitStepState.f18 = resources->effectHandle;
    soundGateRecord = (ActionSoundGateAccess *)AbilityEntry_GetData(actionContext->f20 & 0xffff);
    EfxElement_SetSceneOffsetScale(0x1000);
    MI_CpuFill8(&unitStepState, 0, 0x2c);
    MI_CpuFill8(&scriptState, 0, 0x228);
    MI_CpuFill8(&unitSteps, 0, 0x10);
    ((u32 *)&scriptState)[2] = *(u32 *)((u8 *)battleContext + 0xc90c);
    scriptState.scriptTaskPending = 0;
    scriptState.unitStepState = &unitStepState;
    unitStepState.itemId = actionContext->itemId;
    unitStepState.stepIndex = 0;
    unitSteps.unitStepState = &unitStepState;
    unitStepState.resources = resources;
    unitStepState.actionContext = actionContext;
    unitStepState.battleContext = battleContext;
    abilityId = BattleVisual_GetEffectiveAbilityId(actionContext);
    if (actionContext->h2c & 0x10) abilityId = actionContext->overrideAbilityId;
    BattleVisual_CreateActorRenderCopies(&unitStepState, actionContext);
    if (actionContext->h2c & 0x20) {
        EfxElement_SetOamSpriteDrawingSuppressed(1);
        BattleEffect_SetActorPaletteTransfersSuppressed(1);
    }
    if (resources->scriptVm != 0) {
        TaskUserDataAccess *scriptTask;
        scriptState.itemEffectTable = (u32)&resources->itemEffectCount;
        scriptState.effectHandle = resources->effectHandle;
        scriptState.b10 = 0;
        scriptState.scriptTaskPending = 1;
        scriptState.scriptActionContext = actionContext;
        scriptState.preparedResources = (u32)resources;
        scriptState.actionContext = (u32)actionContext;
        *(void **)((u8 *)resources->scriptVm + 0x21c) = (void *)BattleScript_DispatchActionVisualNative;
        scriptTask = Task_Create(5, BattleVisual_RunActionScriptTask, 0x1400, 0xa9);
        scriptTask->userData = (u32)&scriptState;
        scriptState.scriptTask = (u32)scriptTask;
        Task_Pause((TaskYieldAccess *)scriptState.parentTask);
        ((TaskYieldAccess *)scriptState.parentTask)->yield(1);
    }
    unitSteps.unitSlots = unitSlots;
    fl70 = 0;
    visualDefinition = SystemData_GetAbilityVisualEntry(abilityId);
    if (visualDefinition->p16_3) fl70 |= 1;
    if (Unit_IsType85(actionContext->unit) != 0) EfxPool_ApplyDirectionFlags(&fl70, 2);
    else EfxPool_ApplyDirectionFlags(&fl70, actionContext->b34);
    if (visualDefinition->p16_6) fl70 |= 8;
    effectUnitSlot = actionUnitSlot = 0;
    if (actionContext->unit != 0) {
        effectUnitSlot = actionUnitSlot = (u8)Unit_GetProperty(actionContext->unit, 2);
    }
    unitCount = 0;
    unitLink = func_0207b998(actionContext);
    goto c1;
    b1:
    if (unitLink->unit != 0) {
        unitSlots[unitCount] = Unit_GetProperty(unitLink->unit, 2);
        if (effectUnitSlot == 0) effectUnitSlot = unitSlots[unitCount];
        unitCount++;
    }
    unitLink = func_0207b9a0(actionContext, unitLink);
    c1:
    if (unitLink != 0) goto b1;
    unitSteps.unitCount = unitCount;
    if ((unitCount) != 0) BattleVisual_PresentUnitActionStep(&unitStepState, 0, unitSlots[0], 0);
    unitStepState.f28.b1 = 0;
    if (visualDefinition->h4 == 0xffff || visualDefinition->h4 == 0xfffd) unitStepState.f28.b1 = 1;
    if (resources->effectHandle != 0) {
        r10 = 0;
        goto c2;
        b2:
        BattleVisual_PresentUnitActionStep(&unitStepState, 0, unitSlots[r10], 0);
        r10++;
        c2:
        if ((s32)r10 < unitCount && (s32)r10 < 5) goto b2;
    }
    pendingCurveTask = 0;
    UNPACK(scriptState);
    fM = pendingCurveTask;
    hasActionAnimationId = resources->animationId < 0xff;
    soundCueCount = 0;
    sp20 = 0;
    unitStepState.f28.b7 = 1;
    if (unitCount != 0) {
        BattleVisual_PresentUnitActionStep(&unitStepState, soundCueCount, unitSlots[0], soundCueCount);
        firstLink = func_0207b998(actionContext);
        if (firstLink != 0 && firstLink->renderSourceUnit != 0) {
            WAITLOOP(firstLink->unit, wl1, wl2);
        }
    }
    if (actionContext->unit == 0) actor = 0;
    else actor = UnitActor_FindByUnit(OTHER, actionContext->unit);
    switch (resources->animationId < 0xff) {
    default:
        if (visualDefinition->b6 == 0xfe && visualDefinition->b7 != 0) break;
        BLOCKX(1)
        break;
    case 0:
        break;
    }
    if (visualDefinition->b3 != 0xff && ltff(resources)) {
        if (fC == 0 && visualDefinition->b6 == 0xfe && visualDefinition->b7 != 0) {
            fC = 1;
            YIELD(visualDefinition->b7);
            BLOCKX(2)
        }
    } else {
        fB = 1;
        if (resources->effectHandle != 0) {
            EBLOCK(initialEffectRequest);
        }
        if (fC == 0 && visualDefinition->b6 == 0xfe && visualDefinition->b7 != 0) {
            fC = 1;
            YIELD(visualDefinition->b7);
            BLOCKX(3)
        }
        if (fC == 0 && visualDefinition->b6 == 0xff && visualDefinition->b7 != 0) {
            fC = 1;
            if (actor) UnitActor_SetAnimationPaused(actor, fC);
            YIELD(visualDefinition->b7);
            if (actor) UnitActor_SetAnimationPaused(actor, 0);
        }
    }
    if (actionContext->unit == 0) goto done;
    actor = UnitActor_FindByUnit(OTHER, actionContext->unit);
    firstLink = func_0207b998(actionContext);
    top:
    r10 = 0;
    processUnitSteps = 0;
    if (scriptState.f11a.b12) {
        UNPACK(scriptState);
        scriptState.f11a.b12 = 0;
    }
    if (unitStepState.f28.b4) {
        fB = fA = 1;
        fC = fA; fD = fA; fE = fA; fF = fA; fG = fA; fH = fA; fI = fA; fJ = fA; fK = fA; fL = fA; fM = fA;
    }
    YIELD(1);
    if (actor == 0) cueCount = 0;
    else cueCount = UnitActor_CollectFirstLayerAnimationEvents(buf104, actor);
    if (fA == 0 && Array_ContainsS16(buf104, cueCount, 0) != 0) { r10 = 1; fA = 1; }
    if (fL == 0 && Array_ContainsS16(buf104, cueCount, 2) != 0) { r10 = 1; fL = 1; }
    if (r10 != 0) {
        itemSoundHandled = 0;
        itemEffectEntry = BattleVisual_FindItemEffectResourceEntry(unitStepState.itemId, &resources->itemEffectCount);
        if (unitStepState.f28.b1) {
            if (ItemData_IsTypeFifteenOrSixteen(unitStepState.itemId) != 0) {
                Sound_PlayBattleEffect(0x4b);
                itemSoundHandled = 1;
            } else if (ItemData_IsTypeNineteenOrTwenty(unitStepState.itemId) != 0) {
                if (actionContext->v12 == 0) Sound_PlayBattleEffect(*(u8 *)(ItemData_GetRecord(unitStepState.itemId) + 0xd));
                itemSoundHandled = 1;
            }
        }
        if (itemEffectEntry != 0 && itemSoundHandled == 0) {
            if (unitStepState.f28.b1 && ItemData_IsTypeSeventeen(unitStepState.itemId) != 0) {
                if (soundGateRecord->h2 != 0xfffb) Sound_PlayBattleEffect(0x4c);
            } else if (itemEffectEntry != 0) {
                if (func_02048a3c(unitStepState.itemId) == 0 && !visualDefinition->p16_5) {
                    sp08 = 0;
                    if (actionContext->b35 == 1 || visualDefinition->h4 == 0xfffd) {
                        if (*(u16 *)ItemData_GetRecord(unitStepState.itemId) != 6 && fL == 0) sp08 = 1;
                    }
                    EfxPool_StartMappedSequenceWithInitialData(itemEffectEntry->f0, BattleVisual_SelectItemEffectSequenceIndex((u8)resources->h6), actionUnitSlot, 0, 0, sp08);
                }
                if (func_02048c64(unitStepState.itemId, abilityId) != 0 && itemEffectEntry != 0 && actionContext->v12 == 0) Sound_PlayBattleEffect(*(u16 *)((u8 *)itemEffectEntry + 8));
            }
        }
        if (firstLink == 0 || !firstLink->p1b_4) func_02048c64(unitStepState.itemId, abilityId);
        fA = 1;
    }
    if (fB == 0 && Array_ContainsS16(buf104, cueCount, visualDefinition->b3) != 0) {
        fB = 1;
        if (resources->effectHandle != 0) {
            EBLOCK(cueEffectRequest);
        }
        if (fC == 0 && visualDefinition->b6 == 0xfe && visualDefinition->b7 != 0) {
            fC = 1;
            YIELD(visualDefinition->b7);
            BLOCKX(4)
        }
        if (fC == 0 && visualDefinition->b6 == 0xff && visualDefinition->b7 != 0) {
            if (actor) UnitActor_SetAnimationPaused(actor, 1);
            YIELD(visualDefinition->b7);
            if (actor) UnitActor_SetAnimationPaused(actor, 0);
        }
    }
    if (fM == 0 && Array_ContainsS16(buf104, cueCount, 0xf) != 0) {
        Sound_PlayBattleEffect(0x17);
        fM = 1;
    }
    if (sp20 == 0 && Array_ContainsS16(buf104, cueCount, 0x16) != 0) {
        sp20 = 1;
        Sound_PlayBattleEffect(0x5a);
    }
    if (Array_ContainsS16(buf104, cueCount, 0x15) != 0) {
        switch (soundCueCount) {
        case 0: Sound_PlayBattleEffect(0x30); break;
        case 1: Sound_PlayBattleEffect(0x31); break;
        case 2: Sound_PlayBattleEffect(0x32); break;
        }
        soundCueCount = (u8)(soundCueCount + 1);
    }
    if (fC == 0 && Array_ContainsS16(buf104, cueCount, visualDefinition->b6) != 0) {
        fC = 1;
        if (visualDefinition->b7 != 0) {
            if (actor) UnitActor_SetAnimationPaused(actor, fC);
            YIELD(visualDefinition->b7);
            if (actor) UnitActor_SetAnimationPaused(actor, 0);
        }
    }
    if (fD == 0 && Array_ContainsS16(buf104, cueCount, visualDefinition->b8) != 0) {
        fD = 1;
        if (visualDefinition->b9 != 0) {
            if (actor) UnitActor_SetAnimationPaused(actor, fD);
            YIELD(visualDefinition->b9);
            if (actor) UnitActor_SetAnimationPaused(actor, 0);
        }
    }
    if (fE == 0 && Array_ContainsS16(buf104, cueCount, visualDefinition->ba) != 0) {
        fE = 1;
        if (visualDefinition->bb != 0) {
            if (actor) UnitActor_SetAnimationPaused(actor, fE);
            YIELD(visualDefinition->bb);
            if (actor) UnitActor_SetAnimationPaused(actor, 0);
        }
    }
    if (fK == 0 && Array_ContainsS16(buf104, cueCount, 0x10) != 0) {
        fK = 1;
        Sound_PlayBattleEffect(0x57);
    }
    if (fI == 0 && Array_ContainsS16(buf104, cueCount, 0xe) != 0) {
        fI = 1;
        if (UnitActor_IsBelowFlaggedTileSurfaceByUnit(actionContext->unit) != 0) {
            Unit_GetTilePosition(actionContext->unit, &pr[3], &pr[2]);
            UnitActorManager_QueueFrameSequenceAtTile((u8 *)battleContext + 0x3e0 + 0xc000, pr[3], pr[2], func_02065d80(actionContext->unit) != 0, 1);
        }
    }
    if (fJ == 0 && Array_ContainsS16(buf104, cueCount, 0xd) != 0) {
        fJ = 1;
        if (UnitActor_IsBelowFlaggedTileSurfaceByUnit(actionContext->unit) != 0) {
            Unit_GetTilePosition(actionContext->unit, &pr[1], &pr[0]);
            UnitActorManager_QueueFrameSequenceAtTile((u8 *)battleContext + 0x3e0 + 0xc000, pr[1], pr[0], func_02065d80(actionContext->unit) != 0, 0);
        }
    }
    if (fF == 0 && Array_ContainsS16(buf104, cueCount, 9) != 0) {
        unitStepState.stepIndex = 0;
        processUnitSteps = 1;
        fF = 1;
    }
    if (fG == 0 && Array_ContainsS16(buf104, cueCount, 3) != 0) {
        if (BattleVisual_FirstUnitResultHasMultiplePresentationSteps(actionContext) != 0) unitStepState.stepIndex = 1;
        processUnitSteps = 1;
        fG = 1;
    }
    if (processUnitSteps != 0) {
        if (unitStepState.f28.b1) {
            if (ItemData_IsTypeFifteenOrSixteen(unitStepState.itemId) != 0 || ItemData_IsTypeSeventeen(unitStepState.itemId) != 0) Sound_PlayBattleEffect(*(u8 *)(ItemData_GetRecord(unitStepState.itemId) + 0xd));
        }
        if (firstLink != 0 && firstLink->p1b_4) {
            TaskUserDataAccess *newCurveTask;
            unitStepState.f28.b2 = 1;
            unitStepState.f10 = (u32)firstLink + 0x1c;
            unitStepState.f28.b0 = 1;
            newCurveTask = Task_Create(5, BattleVisual_RunArrowCurveTask, 0x1000, 0xa9);
            pendingCurveTask = (u32)newCurveTask;
            newCurveTask->userData = (u32)&unitStepState;
        } else if (func_02048c64(unitStepState.itemId, abilityId) != 0) {
            TaskUserDataAccess *newCurveTask;
            unitStepState.f28.b2 = 1;
            unitStepState.f10 = (u32)firstLink + 0x1c;
            newCurveTask = Task_Create(5, BattleVisual_RunUnitArrowCurveTask, 0x1000, 0xa9);
            pendingCurveTask = (u32)newCurveTask;
            newCurveTask->userData = (u32)&unitStepState;
        } else if (resources->effectHandle == 0) {
            TaskUserDataAccess *unitStepsTask = Task_Create(5, BattleVisual_RunUnitActionStepsTask, 0x1000, 0xa9);
            unitSteps.task = (u32)unitStepsTask;
            unitStepsTask->userData = (u32)&unitSteps;
        }
    }
    if (fH == 0 && Array_ContainsS16(buf104, cueCount, 1) != 0) {
        fH = 1;
        if (actor != 0) {
            UnitActor_SetAnimationPaused(actor, fH);
            w1: if (BattleVisual_IsItemEffectSequenceWaitComplete(&resources->itemEffectCount) == 0 || unitStepState.f28.b2) { YIELD(1); goto w1; }
            UnitActor_SetAnimationPaused(actor, 0);
            if (actionContext->b35 == 1) {
                UnitActor_UpdateItemVisual(actor, resources->animationId, unitStepState.itemId, *(u16 *)((u8 *)firstLink + 0x9e));
                unitStepState.itemId = *(u16 *)((u8 *)firstLink + 0x9e);
            }
            if (BattleVisual_FirstUnitResultHasMultiplePresentationSteps(actionContext) != 0) unitStepState.stepIndex = 1;
        }
    }
    if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, actionContext->unit) == 0) goto top;
    if (UnitActor_IsAnimationFinished(actor) == 0 && UnitActor_IsAnimationPaused(actor) == 0) goto top;
    if (unitStepState.f28.b5) {
        if (UnitActor_IsAnimationFinished(actor) == 0) goto top;
        unitStepState.f28.b6 = 1;
        goto top;
    }
    if (hasActionAnimationId != 0 && (hasActionAnimationId == 0 || !scriptState.b12.actionAnimationHandled)) goto top;
    if (fB == 0) {
        EBLOCK(finalEffectRequest);
    }
done:
    Efx_WaitForHandleFinishedOrAbsent(resources->effectHandle, battleContext->task);
    { u8 *battleContextBytes = (u8 *)battleContext; goto other_test;
    other_body: YIELD(1);
    other_test: if (UnitActor_AreAllQueuesEmpty(battleContextBytes + 0x1b8 + 0x9c00) == 0) goto other_body; }
    scriptState.b12.b5 = 1;
    if (pendingCurveTask != 0) {
        goto bit_test;
        bit_body: YIELD(1);
        bit_test: if (unitStepState.f28.b2) goto bit_body;
    }
    EfxElement_SetSceneOffsetScale(0x1000);
    if (unitStepState.pendingEffectHandle != 0) {
        goto object_test;
        object_body: YIELD(1);
        object_test: if (Efx_IsHandleSequenceActive(unitStepState.pendingEffectHandle, 4) != 0) goto object_body;
        Efx_RequestHandleRelease(unitStepState.pendingEffectHandle);
        unitStepState.pendingEffectHandle = 0;
    }
    do { YIELD(1); } while (scriptState.scriptTaskPending != 0);
    w2: if (unitSteps.task != 0) { YIELD(1); goto w2; }
    do { YIELD(1); } while (BattleVisual_IsItemEffectSequenceWaitComplete(&resources->itemEffectCount) == 0);
    BattleEffect_SetActorPaletteTransfersSuppressed(0);
    EfxElement_SetOamSpriteDrawingSuppressed(0);
    do { YIELD(1); } while (data_02128340.b2);
    UnitActor_QueueAllAnimationWaits(OTHER);
    {
        s32 queuesEmpty;
        goto investigator_cleanup_cond;
    investigator_cleanup_body:
        YIELD(1);
    investigator_cleanup_cond:
        if (Battle_GetContext() == 0) queuesEmpty = 1;
        else queuesEmpty = UnitActor_AreAllQueuesEmpty(Battle_GetContext() + 0x1b8 + 0x9c00);
        if (queuesEmpty == 0) goto investigator_cleanup_body;
    }
    BattleVisual_ClearActorRenderCopies(&unitStepState);
    goto q_test;
    q_body: YIELD(1);
    q_test: if (BattleVisual_AreTrackedUnitEffectsFinishedOrAbsent(&unitStepState) == 0) goto q_body;
    BattleVisual_ClearTrackedUnitEffects(&unitStepState);
}
