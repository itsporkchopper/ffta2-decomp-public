#include "battle_context.h"
#include "script_vm.h"
typedef struct { u32 f0, f4, f8; void (*waitCallback)(u32); } BattleMapObjectWaitContextView;
typedef struct { u32 unit, mapObjectEntry, queriedValue, operationOutcomeFlags; u16 displacementAnimationId, stateAnimationId; u8 reraiseStatusSet, deferredHidePending; u8 pad16[2]; u8 unitFlagAdditionBits[12]; u8 unitFlagRemovalBits[12]; } BattleMapObjectInteractionRecord;
extern void MI_CpuFill8(void *, u32, u32);
extern u32 *Battle_GetUnitTable(void);
extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern u32 BattleMapObject_FindFirstEntryAtTile(u32, u32, u32);
extern u32 BattleMapObject_FindNextEntryAtTile(u32, u32, u32);
extern s32 BattleMapObject_PassesUnitInteractionFilter(u32);
extern void UnitActor_RequestStatusIconFadeOut(void);
extern BattleContext *Battle_GetContext(void);
extern void BattleCalc_AcquireRuntime(void *);
extern s32 BattleCalc_IsRuntimeReady(void *);
extern u32 Unit_IsReraiseStatusSet(u32);
extern u32 Unit_GetDisplacementAnimationId(u32);
extern u32 BattleMapObject_GetTileData(u32);
extern u32 BattleCalc_CallFunction(void *, s32, u32, const void *, ...);
extern void MI_CpuCopy8(void *, void *, u32);
extern u32 Unit_GetStateAnimationId(u32);
extern void BattleMapObject_RunTileInteractionEffect(BattleMapObjectInteractionRecord *, u32, u32, BattleMapObjectWaitContextView *);
extern void *BattleMapObject_UnlinkEntry(u32, u32);
extern void BattleMapObject_TryClearTileData(void *);
extern void BattleMapObject_ReindexGroupEntries(u32);
extern s32 Unit_TestFlagSafe(u32, u32);
extern s32 Unit_TestKoStatus(u32);
extern s32 Unit_CanTriggerEquipmentRecovery(u32);
extern void BattleCalc_Release(void *);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot(u32);
extern void Obj_RunDismissibleMessagePrompt(u32, s32, BattleMapObjectWaitContextView *);
extern void BattleVisual_BeginPresentationContext(u8 *, u32, BattleMapObjectWaitContextView *);
extern s32 BattleMapObject_RunUnitHideAndItemDrops(BattleMapObjectInteractionRecord *, s32, s32, BattleMapObjectWaitContextView *, u32 *);
extern u32 UnitType_FindAbilityEntryIndex(u32, u32);
extern void Battle_CreateAndResolveUnitAbilityActionList(u32, u32, u32, u32);
extern void BattleVisual_RunActionListPresentations(u8 *, u32);
extern void Battle_ReleaseActionList(u32);
extern void Unit_RecordEquipmentRecoveryUse(u32);
extern void BattleVisual_RunMessageAndUnitSummaryList(u32, BattleMapObjectWaitContextView *);
extern u32 List_Remove(u32, u32);
extern void Mem_Free(u32);
extern void BattleVisual_EndPresentationContext(u8 *, BattleMapObjectWaitContextView *, s32, s32, s32);
extern void UnitActor_QueueStateAnimationByUnit(u8 *, u32, u32);
extern s32 UnitActor_AreAllQueuesEmpty(u8 *);
extern void UnitActor_RequestStatusIconSelectionRebuild(void);
extern void UnitActor_RequestStatusIconFadeIn(void);
extern void *gBattleMapObjectTileInteractionQueryArgumentFormat;
extern void *gBattleMapObjectTileInteractionEffectCalcArgumentFormat;
extern const char gBattleMapObjectPostInteractionEmptyArgumentFormat[];
static inline s32 z6(u32 unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline s32 f20(u32 unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }
typedef struct { u32 f0; } L;
#define SYS ((u8 *)&Battle_GetContext()->calcRuntime)
#define SYS2 ((u8 *)&Battle_GetContext()->actorManager)
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
s32 BattleMapObject_ProcessUnitTileInteractions(u32 mapObjectContext, u32 requestedUnit, u8 requestedTileX, u8 requestedTileY, BattleMapObjectWaitContextView *waitContext)
{
    BattleMapObjectInteractionRecord interactionRecords[8];
    u32 interactionUnits[12];
    u32 notificationHead;
    u32 operationOutcomeFlags;
    u32 nextMapObjectEntry;
    s32 interactionsStarted;
    s32 anyReraiseStatusSet;
    u32 q;
    u32 currentUnit;
    s32 calculationRuntimeNeedsRelease;
    s32 deferredHidePending;
    s32 unitIndex;
    u32 interactionTileX;
    u32 interactionTileY;
    s32 unitCount;
    s32 interactionCount;
    s32 scanIndex;
    s32 fl;
    u32 queriedValue;
    MI_CpuFill8(&notificationHead, 0, 4);
    MI_CpuFill8(interactionRecords, 0, 0x180);
    calculationRuntimeNeedsRelease = 0;
    interactionsStarted = 0;
    interactionCount = 0;
    if (requestedUnit != 0) {
        ((volatile u32 *)interactionUnits)[0] = requestedUnit;
        unitCount = 1;
        goto afterfill;
    }
    unitCount = 0;
    scanIndex = 0;
    goto fc;
fb:
    if (Battle_GetUnitTable()[scanIndex] == 0) goto fnx;
    if (z6(Battle_GetUnitTable()[scanIndex]) != 0) goto fnx;
    if (f20(Battle_GetUnitTable()[scanIndex]) != 0) goto fnx;
    interactionUnits[unitCount] = Battle_GetUnitTable()[scanIndex];
    unitCount++;
fnx:
    scanIndex++;
fc:
    if (scanIndex < 12) goto fb;
afterfill:
    anyReraiseStatusSet = 0;
    unitIndex = 0;
    goto jc;
jb:
    currentUnit = interactionUnits[unitIndex];
    if (requestedUnit != 0) {
        interactionTileX = requestedTileX;
        interactionTileY = requestedTileY;
    } else {
        interactionTileX = Unit_GetBattleSlotProperty(currentUnit, 0x2e) & 0xff;
        interactionTileY = Unit_GetBattleSlotProperty(currentUnit, 0x2f) & 0xff;
    }
    q = BattleMapObject_FindFirstEntryAtTile(mapObjectContext, interactionTileX, interactionTileY);
    goto qc;
qb:
    nextMapObjectEntry = BattleMapObject_FindNextEntryAtTile(q, interactionTileX, interactionTileY);
    if (BattleMapObject_PassesUnitInteractionFilter(currentUnit) == 0) goto qn;
    if (interactionsStarted == 0) {
        UnitActor_RequestStatusIconFadeOut();
        if (calculationRuntimeNeedsRelease == 0) {
            BattleCalc_AcquireRuntime(SYS);
            do {
                waitContext->waitCallback(1);
            } while (BattleCalc_IsRuntimeReady(SYS) == 0);
            calculationRuntimeNeedsRelease = 1;
        }
        interactionsStarted = 1;
    }
    anyReraiseStatusSet = anyReraiseStatusSet | Unit_IsReraiseStatusSet(currentUnit);
    interactionRecords[interactionCount].reraiseStatusSet = anyReraiseStatusSet;
    interactionRecords[interactionCount].displacementAnimationId = Unit_GetDisplacementAnimationId(currentUnit);
    queriedValue = BattleCalc_CallFunction(SYS, 4, 0x4001, &gBattleMapObjectTileInteractionQueryArgumentFormat, currentUnit, BattleMapObject_GetTileData(q), 0);
    operationOutcomeFlags = BattleCalc_CallFunction(SYS, 0, 0x4001, &gBattleMapObjectTileInteractionEffectCalcArgumentFormat, currentUnit, BattleMapObject_GetTileData(q), queriedValue, 0);
    MI_CpuCopy8(Battle_GetContext()->calcRuntime.unitFlagAdditionBits, interactionRecords[interactionCount].unitFlagAdditionBits, 0xc);
    MI_CpuCopy8(Battle_GetContext()->calcRuntime.unitFlagRemovalBits, interactionRecords[interactionCount].unitFlagRemovalBits, 0xc);
    interactionRecords[interactionCount].stateAnimationId = Unit_GetStateAnimationId(currentUnit);
    interactionRecords[interactionCount].unit = currentUnit;
    interactionRecords[interactionCount].mapObjectEntry = q;
    interactionRecords[interactionCount].queriedValue = queriedValue;
    interactionRecords[interactionCount].operationOutcomeFlags = operationOutcomeFlags;
    interactionCount = (s32)((u32)interactionCount + 1);
qn:
    q = nextMapObjectEntry;
qc:
    if (q != 0) goto qb;
    unitIndex++;
jc:
    if (unitIndex < unitCount) goto jb;
    if (interactionsStarted == 0) return 0;
    if (interactionsStarted != 0) {
    if (calculationRuntimeNeedsRelease != 0) {
        BattleCalc_Release(SYS);
        calculationRuntimeNeedsRelease = 0;
    }
    UnitActor_CopyDirectionAndPlacementToBattleSlot(currentUnit);
    Obj_RunDismissibleMessagePrompt(0x90e3, -1, waitContext);
    }
    if (requestedUnit != 0 && interactionCount != 0) BattleVisual_BeginPresentationContext((u8 *)Battle_GetContext(), 0, waitContext);
    fl = 0;
    scanIndex = 0;
    goto c3;
b3:
    BattleMapObject_RunTileInteractionEffect(&interactionRecords[scanIndex], interactionTileX, interactionTileY, waitContext);
    BattleMapObject_TryClearTileData(BattleMapObject_UnlinkEntry(mapObjectContext, interactionRecords[scanIndex].mapObjectEntry));
    BattleMapObject_ReindexGroupEntries(2);
    BattleMapObject_ReindexGroupEntries(1);
    if (Unit_TestFlagSafe(interactionRecords[scanIndex].unit, 2) != 0) goto set;
    if (Unit_TestKoStatus(interactionRecords[scanIndex].unit) == 0) goto n3;
set:
    fl = 1;
n3:
    scanIndex++;
c3:
    if (scanIndex < interactionCount) goto b3;
    deferredHidePending = 0;
    if (fl != 0) {
        if (calculationRuntimeNeedsRelease == 0) {
            BattleCalc_AcquireRuntime(SYS);
            do {
                waitContext->waitCallback(1);
            } while (BattleCalc_IsRuntimeReady(SYS) == 0);
            calculationRuntimeNeedsRelease = 1;
        }
        deferredHidePending = BattleMapObject_RunUnitHideAndItemDrops(interactionRecords, interactionCount, 1, waitContext, &notificationHead);
    }
    if (anyReraiseStatusSet != 0) goto l9a4;
    if (Unit_CanTriggerEquipmentRecovery(requestedUnit) == 0) goto lad0;
l9a4:
    if (calculationRuntimeNeedsRelease == 0) {
        BattleCalc_AcquireRuntime(SYS);
        do {
            waitContext->waitCallback(1);
        } while (BattleCalc_IsRuntimeReady(SYS) == 0);
    }
    scanIndex = 0;
    goto c4;
b4:
    if (Unit_TestKoStatus(interactionRecords[scanIndex].unit) == 0) goto n4;
    if (interactionRecords[scanIndex].reraiseStatusSet != 0) goto do4;
    if (Unit_CanTriggerEquipmentRecovery(interactionRecords[scanIndex].unit) == 0) goto n4;
do4:
    Battle_CreateAndResolveUnitAbilityActionList(interactionRecords[scanIndex].unit, 0x3b, (u16)UnitType_FindAbilityEntryIndex(0x3b, 3), 3);
    BattleVisual_RunActionListPresentations((u8 *)Battle_GetContext(), Battle_GetContext()->currentActionList);
    Battle_ReleaseActionList(Battle_GetContext()->currentActionList);
    Battle_GetContext()->currentActionList = 0;
    if (interactionRecords[scanIndex].reraiseStatusSet == 0) Unit_RecordEquipmentRecoveryUse(interactionRecords[scanIndex].unit);
n4:
    scanIndex++;
c4:
    if (scanIndex < interactionCount) goto b4;
    BattleCalc_Release(SYS);
    UnitActor_CopyDirectionAndPlacementToBattleSlot(currentUnit);
    calculationRuntimeNeedsRelease = 0;
lad0:
    if (notificationHead != 0) {
        BattleVisual_RunMessageAndUnitSummaryList(notificationHead, waitContext);
        goto hc1;
    hb1:
        q = notificationHead;
        notificationHead = List_Remove(q, q);
        Mem_Free(q);
    hc1:
        if (notificationHead != 0) goto hb1;
    }
    if (calculationRuntimeNeedsRelease != 0) BattleCalc_Release(SYS);
    if (requestedUnit != 0 && interactionCount != 0) {
        BattleVisual_EndPresentationContext((u8 *)Battle_GetContext(), waitContext, deferredHidePending, deferredHidePending, 0);
        ScriptVm_PushArguments(Battle_GetContext()->battleScriptVm, gBattleMapObjectPostInteractionEmptyArgumentFormat);
        ScriptVm_CallFunction(Battle_GetContext()->battleScriptVm, 3, 1);
        if (deferredHidePending != 0) {
            BattleVisual_BeginPresentationContext((u8 *)Battle_GetContext(), 0, waitContext);
            BattleMapObject_RunUnitHideAndItemDrops(interactionRecords, interactionCount, 0, waitContext, &notificationHead);
            BattleVisual_EndPresentationContext((u8 *)Battle_GetContext(), waitContext, 0, 0, 1);
        }
        if (notificationHead != 0) {
            BattleVisual_RunMessageAndUnitSummaryList(notificationHead, waitContext);
            goto hc2;
        hb2:
            q = notificationHead;
            notificationHead = List_Remove(q, q);
            Mem_Free(q);
        hc2:
            if (notificationHead != 0) goto hb2;
        }
        scanIndex = 0;
        goto c5;
b5:
        UnitActor_QueueStateAnimationByUnit(SYS2, interactionRecords[scanIndex].unit, 0);
        scanIndex++;
c5:
        if (scanIndex < interactionCount) goto b5;
w5:
        waitContext->waitCallback(1);
        if (Battle_GetContext() == 0) fl = 1;
        else fl = UnitActor_AreAllQueuesEmpty(SYS2);
        if (fl == 0) goto w5;
        UnitActor_RequestStatusIconSelectionRebuild();
        UnitActor_RequestStatusIconFadeIn();
    }
    return interactionsStarted;
}
