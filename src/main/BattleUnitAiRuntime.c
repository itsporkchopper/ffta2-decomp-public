#include "battle_context.h"
#include "script_vm.h"

typedef struct {
    u8 pad[0xc];
    s32 (*yieldCallback)(s32);
} BattleUnitAiWaitContext;

#include "battle_action.h"

typedef struct {
    u32 queued : 1;
} BattleUnitAiScriptWorkerQueueHandle;

BattleUnitAiScriptWorkerQueueHandle gBattleUnitAiScriptWorkerQueueHandleStorage;
extern const char gBattleUnitAiProgramPathFormatStorage[];
extern u8 gBattleUnitAiScriptEntryArgumentFormat[];

extern void OS_SPrintf(void *, const char *, ...);
extern s32 FileEntry_HasFreeSlot(s32);
extern s32 FileEntry_Open(void *);
extern s32 FileEntry_GetSize(s32);
extern void FileEntry_Close(s32);
extern s32 Mem_AllocHeap5(s32 signedSize);
extern void FileEntry_StartRead(s32, s32, s32);
extern s32 FileEntry_IsDone(s32);
extern s32 ScriptBuiltin_DispatchGameDataOperations(void *vmContext, u32 operationCode);
extern s32 Unit_GetBattleSlotProperty(u32 unit, s32 propertyId);
extern s32 Unit_TestFlag(u32 unit, s32 flagIndex);
extern s32 Unit_TestFlagSafe(s32, s32);
extern s32 Unit_GetProperty(u32 unit, s32 propertyId);
extern s32 Unit_AreOnOpposingSides(u32 firstUnit, u32 secondUnit);
extern s32 Unit_PassesObserverHiddenStateFilter(u32 observerUnit, u32 observedUnit);
extern s32 Unit_TestKoStatus(u32 unit);
extern BattleContext *Battle_GetContext(void);
extern void BattleCalc_AcquireRuntime(void *);
extern s32 BattleCalc_IsRuntimeReady(void *);
extern void BattleCalc_Release(void *);
extern UnitActor *UnitActor_FindByUnit(void *, s32);
extern void Map_GetTileDimensions(u8 *, u8 *);
extern s32 Battle_AllocateTileSearchRequest(s32, s32);
extern void Battle_InitializeTileSearchRequestFromUnit(s32, s32);
extern void Battle_EnqueueTileSearchRequest(s32);
extern s32 Battle_IsTileSearchRequestQueued(s32);
extern void MI_CpuFill8(void *, s32, s32);
extern u32 Rand_NextU32(u32 a);
extern s32 Battle_HasFilteredUnitWithTable20Record204Flag(UnitAiRuntime *);
extern s32 UnitList_CollectUnits(s32, s32, s32 *, s32);
extern s32 Mem_AllocHeap6OrHeap5Tail(s32);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void Battle_ResetActionCommands(void *);
extern void CallbackQueue_CancelHeadAndRestartWorker(u32);
extern void Mem_Free(void *);
extern s32 Thread_CallWithTemporaryStack(void *callback, u32 *stackBase, u32 stackBytes, u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern s32 abs(s32 value);
extern u32 *Battle_GetUnitTable(void);
extern void UnitList_BuildFilteredSortedBattleUnits(UnitAiRuntime *, s32, s32);
extern void *UnitList_GetFilteredBattleUnitAtIndex(UnitAiRuntime *, s32);
extern UnitAiAbilityList *Battle_GetCurrentAiAbilityList(UnitAiRuntime *runtime);
extern s32 Ability_PassesAiFilterModeOne(u32);
extern s32 Ability_PassesAiFilterModeFour(u32);
extern s32 Ability_PassesAiFilterModeThree(u32);
extern s32 Battle_RandomizeAndSortAiAbilityRecordsForLimit(UnitAiAbilityRecord *records, s32 count, s32 limit);
extern s32 Battle_DispatchAiVmNative(ScriptVm *vm, u32 functionId);
extern s32 Battle_BuildUnitAiAbilityEvaluationRecords(u32 actingUnit, void *evaluationRecordsOut, s32 maxRecordCount, s32 applyRestrictedAbilityFilter, s32 addSearchNodeValueLimit, void *evaluationFlagsOut);
extern s32 CallbackQueue_IsHandlePending(u32 handle);
extern s32 CallbackQueue_CountPendingEntries(s32 bankIndex);
extern u32 CallbackQueue_Enqueue(void *callbackAddress, s32 bankIndex, s32 callbackArgument, void *completionCallbackAddress);

void Battle_InitializeAndRunUnitAiScript(void);

void Battle_ResetUnitAiRuntimeState(void)
{
    gBattleCurrentUnitAiRuntime[0] = 0;
    gBattleUnitAiScriptWorkerQueueHandleStorage.queued = 0;
}

UnitAiGridCell *Battle_GetAiGridCellRecord(UnitAiRuntime *runtime, s32 x, s32 y)
{
    return &runtime->gridCells[(u16)(runtime->gridWidthTiles * y + x)];
}

s32 FileEntry_LoadFormattedBlocking(BattleUnitAiWaitContext *waitContext, const char *pathFormat, s32 programIndex, UnitAiProgramLoad *load)
{
    u8 pathBuffer[0x104];
    s32 r;
    OS_SPrintf(pathBuffer, pathFormat, programIndex);
    while (FileEntry_HasFreeSlot(waitContext->yieldCallback(1)) == 0) {
    }
    load->fileHandle = FileEntry_Open(pathBuffer);
    r = FileEntry_GetSize(load->fileHandle);
    if (r == 0) {
        FileEntry_Close(load->fileHandle);
        load->fileHandle = 0;
        return FileEntry_LoadFormattedBlocking(waitContext, pathFormat, programIndex, load);
    }
    load->buffer = Mem_AllocHeap5(r);
    FileEntry_StartRead(load->fileHandle, load->buffer, r);
    do {
        waitContext->yieldCallback(1);
    } while (FileEntry_IsDone(load->fileHandle) == 0);
    FileEntry_Close(load->fileHandle);
    load->fileHandle = 0;
    r = load->buffer;
    load->buffer = 0;
    return r;
}

s32 Battle_DispatchUnitAiGameDataNative(void *vmContext, s32 msg)
{
    switch (msg) {
    case 5:
    case 6:
        return 2;
    }
    return ScriptBuiltin_DispatchGameDataOperations(vmContext, msg);
}

s32 Battle_ResolveUnitAiProgramIndex(u32 unit)
{
    s32 programIndex = Unit_GetBattleSlotProperty(unit, 0x39);
    switch (programIndex) {
    case 2:
    case 3:
    case 0x12:
    case 0x13:
        break;
    default:
        if (Unit_TestFlag(unit, 0xa) != 0) programIndex = 0;
        if (Unit_TestFlag(unit, 0x1d) != 0 || Unit_TestFlag(unit, 0x1e) != 0) programIndex = 0xff;
        break;
    }
    return programIndex;
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
static inline s32 Battle_UnitAiTestSafeFlags1fOr46(s32 unit)
{
    if (Unit_TestFlagSafe(unit, 0x1f) != 0 || Unit_TestFlagSafe(unit, 0x46) != 0) return 1;
    return 0;
}
void Battle_InitializeUnitAiRuntime(s32 actingUnit, BattleUnitAiWaitContext *waitContext, s32 controlFlags)
{
    u8 gridWidthTiles, gridHeightTiles, searchMapWidthTiles, searchMapHeightTiles;
    s32 resourceSampleUnits[12];
    UnitActor *unitActor;
    UnitAiRuntime *aiRuntime;
    s32 one, runtimeTailByteCount, flag, programIndex;
    s32 i;
    s32 n;
    s32 cnt;
    s32 primaryResourceMeanAccumulator;
    BattleContext *battleContext = Battle_GetContext();
    battleContext->runtimeActivityCount = battleContext->runtimeActivityCount + 1;
    BattleCalc_AcquireRuntime((u8 *)&Battle_GetContext()->calcRuntime);
    unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, actingUnit);
    if (unitActor->tileSearchRequest == 0) {
        Map_GetTileDimensions(&searchMapWidthTiles, &searchMapHeightTiles);
        unitActor->tileSearchRequest = (void *)Battle_AllocateTileSearchRequest(searchMapWidthTiles, searchMapHeightTiles);
        Battle_InitializeTileSearchRequestFromUnit((s32)unitActor->tileSearchRequest, actingUnit);
        Battle_EnqueueTileSearchRequest((s32)unitActor->tileSearchRequest);
    }
    one = 1;
l0:
    if (Battle_IsTileSearchRequestQueued((s32)unitActor->tileSearchRequest) != 0) {
        waitContext->yieldCallback(one);
        goto l0;
    }
    Map_GetTileDimensions(&gridWidthTiles, &gridHeightTiles);
    runtimeTailByteCount = (gridWidthTiles * gridHeightTiles - 1) * 4 + 0x10;
    aiRuntime = (UnitAiRuntime *)Mem_AllocHeap5(runtimeTailByteCount + 0x11000);
    gBattleCurrentUnitAiRuntime[1] = aiRuntime;
    MI_CpuFill8(aiRuntime, 0, runtimeTailByteCount + 0x11000);
    aiRuntime->actingUnit = actingUnit;
    aiRuntime->gridWidthTiles = gridWidthTiles;
    aiRuntime->gridHeightTiles = gridHeightTiles;
    aiRuntime->controlFlags = controlFlags;
    aiRuntime->sourceTileX = Unit_GetBattleSlotProperty(actingUnit, 0x2e);
    aiRuntime->sourceTileY = Unit_GetBattleSlotProperty(actingUnit, 0x2f);
    n = 0;
    i = n;
    cnt = gridWidthTiles * gridHeightTiles;
    goto c1;
l1:
    aiRuntime->gridCells[n].randomKey = Rand_NextU32(i);
    n++;
c1:
    if (n < cnt) goto l1;
    if (Unit_TestFlag(actingUnit, 0x20) != 0) aiRuntime->controlFlags &= ~1;
    flag = Battle_UnitAiTestSafeFlags1fOr46(actingUnit);
    if (flag != 0) aiRuntime->controlFlags &= ~2;
    if (Battle_HasFilteredUnitWithTable20Record204Flag(aiRuntime) != 0) aiRuntime->controlFlags |= 8;
    n = UnitList_CollectUnits(5, 0, resourceSampleUnits, 0xc);
    cnt = 0;
    primaryResourceMeanAccumulator = 0;
    if (Unit_TestFlag(actingUnit, 0x1d) != 0) {
        i = 0;
        goto c2;
    l2:
        primaryResourceMeanAccumulator += Unit_GetProperty(resourceSampleUnits[i], 0x1d);
        cnt++;
        i++;
    c2:
        if (i < n) goto l2;
    } else if (Unit_TestFlag(actingUnit, 0x1e) != 0) {
        i = 0;
        goto c3a;
    l3a:
        if (Unit_AreOnOpposingSides(resourceSampleUnits[i], actingUnit) == 0) {
            primaryResourceMeanAccumulator += Unit_GetProperty(resourceSampleUnits[i], 0x1d);
            cnt++;
        }
        i++;
    c3a:
        if (i < n) goto l3a;
    } else {
        i = 0;
        goto c3b;
    l3b:
        if (Unit_AreOnOpposingSides(resourceSampleUnits[i], actingUnit) != 0) {
            primaryResourceMeanAccumulator += Unit_GetProperty(resourceSampleUnits[i], 0x1d);
            cnt++;
        }
        i++;
    c3b:
        if (i < n) goto l3b;
    }
    if (cnt != 0) {
        primaryResourceMeanAccumulator = primaryResourceMeanAccumulator / cnt;
        if (primaryResourceMeanAccumulator == 0) primaryResourceMeanAccumulator = 2;
        aiRuntime->scoreRollScale = (u32)Rand_NextU32(0) % (u32)primaryResourceMeanAccumulator;
    }
    programIndex = Battle_ResolveUnitAiProgramIndex(actingUnit);
    aiRuntime->programIndex = (u8)programIndex;
    n = (s32)(aiRuntime->scriptProgram = (void *)FileEntry_LoadFormattedBlocking(waitContext, gBattleUnitAiProgramPathFormatStorage, programIndex, &aiRuntime->programLoad));
    i = 0;
    cnt = ScriptVm_GetContextSizeForProgram((ScriptVmProgram *)n, 0x1000);
    if (cnt > 0) i = cnt;
    aiRuntime->scriptVm = (ScriptVm *)Mem_AllocHeap6OrHeap5Tail(i);
    goto c4;
l4:
    waitContext->yieldCallback(1);
c4:
    if (BattleCalc_IsRuntimeReady((u8 *)&Battle_GetContext()->calcRuntime) == 0) goto l4;
    aiRuntime->scriptWorkerStack = (void *)Mem_AllocFromHeap(0xc, 0x1700, 4, 0);
    MI_CpuFill8(aiRuntime->scriptWorkerStack, 0xff, 0x1700);
    Battle_ResetActionCommands((void *)Battle_GetContext());
    gBattleCurrentUnitAiRuntime[1] = 0;
    gBattleCurrentUnitAiRuntime[0] = aiRuntime;
}
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

void Battle_ReleaseUnitAiRuntime(void)
{
    BattleCalc_Release((u8 *)&Battle_GetContext()->calcRuntime);
    if ((u32)gBattleUnitAiScriptWorkerQueueHandleStorage.queued != 0) {
        CallbackQueue_CancelHeadAndRestartWorker(*(u32 *)&gBattleUnitAiScriptWorkerQueueHandleStorage);
        gBattleUnitAiScriptWorkerQueueHandleStorage.queued = 0;
    }
    if (gBattleCurrentUnitAiRuntime[0] != 0) {
        if (gBattleCurrentUnitAiRuntime[0]->programLoad.fileHandle != 0) FileEntry_Close(gBattleCurrentUnitAiRuntime[0]->programLoad.fileHandle);
        if (gBattleCurrentUnitAiRuntime[0]->programLoad.buffer != 0) Mem_Free((void *)gBattleCurrentUnitAiRuntime[0]->programLoad.buffer);
        if (gBattleCurrentUnitAiRuntime[0]->scriptVm != 0) ScriptVm_Destroy(gBattleCurrentUnitAiRuntime[0]->scriptVm);
        if (gBattleCurrentUnitAiRuntime[0]->scriptProgram != 0) Mem_Free(gBattleCurrentUnitAiRuntime[0]->scriptProgram);
        if (gBattleCurrentUnitAiRuntime[0]->unk_14 != 0) Mem_Free(gBattleCurrentUnitAiRuntime[0]->unk_14);
        if (gBattleCurrentUnitAiRuntime[0]->scriptWorkerStack != 0) Mem_Free(gBattleCurrentUnitAiRuntime[0]->scriptWorkerStack);
        Mem_Free(gBattleCurrentUnitAiRuntime[0]);
        gBattleCurrentUnitAiRuntime[0] = 0;
        Battle_GetContext()->runtimeActivityCount--;
    }
    if (gBattleCurrentUnitAiRuntime[1] != 0) {
        gBattleCurrentUnitAiRuntime[0] = gBattleCurrentUnitAiRuntime[1];
        gBattleCurrentUnitAiRuntime[1] = 0;
        Battle_ReleaseUnitAiRuntime();
    }
    gBattleCurrentUnitAiRuntime[1] = 0;
}

s32 Battle_IsUnitAiScriptWorkerPending(void)
{
    if (gBattleCurrentUnitAiRuntime[0] == 0) return 0;
    return (gBattleCurrentUnitAiRuntime[0]->scriptFlags & 2) == 0;
}

void Battle_MarkUnitAiScriptWorkerComplete(void)
{
    gBattleCurrentUnitAiRuntime[0]->scriptWorkerComplete = 1;
}

void Battle_RunUnitAiScriptWorker(u32 a)
{
    Thread_CallWithTemporaryStack(Battle_InitializeAndRunUnitAiScript, (u32 *)gBattleCurrentUnitAiRuntime[0]->scriptWorkerStack, 0x1700, a, 0, 0, 0);
}

#pragma opt_loop_invariants off
void Battle_AccumulateUnitInfluenceOnAiGrid(UnitAiRuntime *aiContext, u32 influenceSourceUnit)
{
    s32 gridTileY;
    u32 contributingUnit;
    s32 usePrimaryInfluenceChannel;
    s32 gridTileX;
    s32 accumulatedInfluence;
    s32 influenceRadius;
    s32 distanceWeight;
    s32 unitTileY;
    UnitAiRuntime *gridContext;
    s32 unitTileX;
    s32 tileDistance;
    UnitAiGridCell *gridCell;
    gridContext = aiContext;
    contributingUnit = influenceSourceUnit;
    usePrimaryInfluenceChannel = Unit_AreOnOpposingSides(gridContext->actingUnit, contributingUnit);
    if (usePrimaryInfluenceChannel != 0) {
        if (Unit_PassesObserverHiddenStateFilter(gridContext->actingUnit, contributingUnit) == 0) return;
    }
    if (Unit_TestFlag(gridContext->actingUnit, 0x1d) != 0) {
        if (Rand_NextU32(0) % 100 > 0x32) usePrimaryInfluenceChannel ^= 1;
    }
    if (Unit_TestFlag(gridContext->actingUnit, 0x1e) != 0) usePrimaryInfluenceChannel ^= 1;
    unitTileX = Unit_GetBattleSlotProperty(contributingUnit, 0x2e);
    unitTileY = Unit_GetBattleSlotProperty(contributingUnit, 0x2f);
    influenceRadius = Unit_GetBattleSlotProperty(contributingUnit, 0x34);
    if (influenceRadius != 0) influenceRadius++;
    gridTileY = 0;
    goto ycond;
yb:
    gridTileX = 0;
    goto xcond;
xb:
    tileDistance = abs(gridTileX - unitTileX) + abs(gridTileY - unitTileY);
    if (tileDistance > influenceRadius) goto xn;
    gridCell = Battle_GetAiGridCellRecord(gridContext, (u8)gridTileX, (u8)gridTileY);
    distanceWeight = influenceRadius - tileDistance;
    if (usePrimaryInfluenceChannel != 0) {
        accumulatedInfluence = gridCell->primaryInfluence + distanceWeight + 1;
        if (accumulatedInfluence > 0xff) accumulatedInfluence = 0xff;
        gridCell->primaryInfluence = accumulatedInfluence;
    } else {
        accumulatedInfluence = gridCell->secondaryInfluence + distanceWeight + 1;
        if (accumulatedInfluence > 0xff) accumulatedInfluence = 0xff;
        gridCell->secondaryInfluence = accumulatedInfluence;
    }
xn:
    gridTileX++;
xcond:
    if (gridTileX < gridContext->gridWidthTiles) goto xb;
    gridTileY++;
ycond:
    if (gridTileY < gridContext->gridHeightTiles) goto yb;
}
#pragma opt_loop_invariants reset

static inline BOOL Battle_UnitAiTestProperty8Bit5(u32 unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }
void Battle_AccumulateAiUnitInfluenceGrid(UnitAiRuntime *aiContext, BattleUnitAiWaitContext *yieldContext)
{
    u32 candidateUnit;
    s32 unitTableIndex;
    s32 processedUnitsSinceYield;
    unitTableIndex = processedUnitsSinceYield = 0;
    goto cond;
body:
    {
        candidateUnit = Battle_GetUnitTable()[unitTableIndex];
        if (candidateUnit == 0) goto next;
        if (Unit_PassesObserverHiddenStateFilter(aiContext->actingUnit, candidateUnit) == 0) goto next;
        if (Battle_UnitAiTestProperty8Bit5(candidateUnit)) goto next;
        if (Unit_TestKoStatus(candidateUnit) != 0) goto next;
        if (candidateUnit == aiContext->actingUnit) goto next;
        Battle_AccumulateUnitInfluenceOnAiGrid(aiContext, candidateUnit);
        processedUnitsSinceYield++;
        if (yieldContext != 0 && processedUnitsSinceYield >= 3) {
            processedUnitsSinceYield = 0;
            yieldContext->yieldCallback(1);
        }
    }
next:
    unitTableIndex++;
cond:
    if (unitTableIndex < 0x12) goto body;
}

s32 Battle_GetAiAbilityCandidateLimit(UnitAiRuntime *aiContext)
{
    if (Unit_TestFlag(aiContext->actingUnit, 0xa) != 0) return 1;
    if (Unit_TestFlag(aiContext->actingUnit, 0x1e) != 0 || Unit_TestFlag(aiContext->actingUnit, 0x1d) != 0) return 4;
    if (aiContext->programIndex != 0xff) return 0x20;
    return 8;
}

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Battle_MarkDistantRedundantAiAbilities(UnitAiRuntime *aiContext)
{
    UnitAiAbilityRecord *abilityRecord;
    s32 abilityIndex;
    s32 modeThreeAbilityCount;
    s32 modeOneOrFourAbilityCount;
    UnitAiAbilityList *abilityList;
    void *firstFilterUnit;
    void *secondFilterUnit;
    s32 firstFilterTileX, firstFilterTileY, secondFilterTileX, secondFilterTileY;
    if (aiContext->programIndex != 0xff) return;
    UnitList_BuildFilteredSortedBattleUnits(aiContext, 1, 0);
    firstFilterUnit = UnitList_GetFilteredBattleUnitAtIndex(aiContext, 0);
    UnitList_BuildFilteredSortedBattleUnits(aiContext, 2, 0);
    secondFilterUnit = UnitList_GetFilteredBattleUnitAtIndex(aiContext, 0);
    abilityList = Battle_GetCurrentAiAbilityList(aiContext);
    modeThreeAbilityCount = 0;
    modeOneOrFourAbilityCount = 0;
    if (firstFilterUnit != 0) {
        firstFilterTileX = Unit_GetBattleSlotProperty((u32)firstFilterUnit, 0x2e) & 0xff;
        firstFilterTileY = Unit_GetBattleSlotProperty((u32)firstFilterUnit, 0x2f) & 0xff;
    }
    if (secondFilterUnit != 0) {
        secondFilterTileX = Unit_GetBattleSlotProperty((u32)secondFilterUnit, 0x2e) & 0xff;
        secondFilterTileY = Unit_GetBattleSlotProperty((u32)secondFilterUnit, 0x2f) & 0xff;
    }
    abilityIndex = 0;
    goto c1;
b1:
    {
        abilityRecord = &abilityList->records[abilityIndex];
        if (abilityRecord->abilityId == 0x31f) goto n1;
        if (Ability_PassesAiFilterModeOne(abilityRecord->abilityId) != 0 || Ability_PassesAiFilterModeFour(abilityRecord->abilityId) != 0) {
            modeOneOrFourAbilityCount++;
        } else if (Ability_PassesAiFilterModeThree(abilityRecord->abilityId) != 0) {
            modeThreeAbilityCount++;
        }
    }
n1:
    abilityIndex++;
c1:
    if (abilityIndex < abilityList->abilityRecordCount) goto b1;
    abilityIndex = 0;
    goto c2;
b2:
    {
        abilityRecord = &abilityList->records[abilityIndex];
        if (abilityRecord->abilityId == 0x31f) goto n2;
        if (Ability_PassesAiFilterModeOne(abilityRecord->abilityId) != 0 || Ability_PassesAiFilterModeFour(abilityRecord->abilityId) != 0) {
            if (secondFilterUnit != 0 && modeOneOrFourAbilityCount > 1) {
                if (abs(secondFilterTileX - aiContext->sourceTileX) + abs(secondFilterTileY - aiContext->sourceTileY) > abilityRecord->rangeEstimate) {
                    abilityRecord->listExclusionMark = 1;
                    abilityRecord->distanceExclusionMark = 1;
                    modeOneOrFourAbilityCount--;
                }
            }
        } else if (Ability_PassesAiFilterModeThree(abilityRecord->abilityId) != 0 && firstFilterUnit != 0) {
            if (modeThreeAbilityCount > 1) {
                if (abs(firstFilterTileX - aiContext->sourceTileX) + abs(firstFilterTileY - aiContext->sourceTileY) > abilityRecord->rangeEstimate) {
                    abilityRecord->listExclusionMark = 1;
                    abilityRecord->distanceExclusionMark = 1;
                    modeOneOrFourAbilityCount--;
                }
            }
        }
    }
n2:
    abilityIndex++;
c2:
    if (abilityIndex < abilityList->abilityRecordCount) goto b2;
}
#pragma opt_lifetimes reset

void Battle_MarkExcessAiAbilityCandidates(UnitAiRuntime *aiContext)
{
    UnitAiAbilityList *abilityList = Battle_GetCurrentAiAbilityList(aiContext);
    s16 i = Battle_RandomizeAndSortAiAbilityRecordsForLimit(abilityList->records, abilityList->abilityRecordCount, Battle_GetAiAbilityCandidateLimit(aiContext));
    goto cond;
body:
    if (abilityList->records[(u32)i].abilityId != 0x31f) abilityList->records[(u32)i].listExclusionMark = 1;
    i++;
cond:
    if (i < abilityList->abilityRecordCount) goto body;
}
#pragma opt_strength_reduction reset

void Battle_InitializeAndRunUnitAiScript(void)
{
    UnitAiRuntime *battleCurrentUnitAiRuntime = gBattleCurrentUnitAiRuntime[0];
    UnitAiAbilityList *abilityList;
    s32 addSearchNodeValueLimit;
    battleCurrentUnitAiRuntime->scriptFlags |= 1;
    Battle_AccumulateAiUnitInfluenceGrid(battleCurrentUnitAiRuntime, 0);
    addSearchNodeValueLimit = (battleCurrentUnitAiRuntime->controlFlags & 2) != 0;
    abilityList = Battle_GetCurrentAiAbilityList(battleCurrentUnitAiRuntime);
    abilityList->abilityRecordCount = Battle_BuildUnitAiAbilityEvaluationRecords(battleCurrentUnitAiRuntime->actingUnit, Battle_GetCurrentAiAbilityList(battleCurrentUnitAiRuntime)->records, 0x20, 0, addSearchNodeValueLimit, &battleCurrentUnitAiRuntime->abilityEvaluationFlags);
    Battle_GetCurrentAiAbilityList(battleCurrentUnitAiRuntime)->abilityRecordCount = Battle_RandomizeAndSortAiAbilityRecordsForLimit(Battle_GetCurrentAiAbilityList(battleCurrentUnitAiRuntime)->records, Battle_GetCurrentAiAbilityList(battleCurrentUnitAiRuntime)->abilityRecordCount, Battle_GetCurrentAiAbilityList(battleCurrentUnitAiRuntime)->abilityRecordCount);
    Battle_MarkDistantRedundantAiAbilities(battleCurrentUnitAiRuntime);
    Battle_MarkExcessAiAbilityCandidates(battleCurrentUnitAiRuntime);
    battleCurrentUnitAiRuntime->abilityCostBudget = Unit_GetProperty(battleCurrentUnitAiRuntime->actingUnit, 0x1f);
    Battle_GetContext()->calcRuntime.lawRuntime.vm->nativeCallback = (ScriptVmNativeHandler)Battle_DispatchUnitAiGameDataNative;
    MI_CpuFill8(battleCurrentUnitAiRuntime->scriptVm, 0, SCRIPT_VM_HEADER_SIZE);
    ScriptVm_BindProgram(battleCurrentUnitAiRuntime->scriptVm, (ScriptVmProgram *)battleCurrentUnitAiRuntime->scriptProgram, 0x1000, (ScriptVmNativeHandler)Battle_DispatchAiVmNative);
    ScriptVm_PrepareEntryCall(battleCurrentUnitAiRuntime->scriptVm, gBattleUnitAiScriptEntryArgumentFormat, battleCurrentUnitAiRuntime->actingUnit, battleCurrentUnitAiRuntime->controlFlags);
    battleCurrentUnitAiRuntime->scriptVm->restrictedMode = 1;
    ScriptVm_ResumeAfterDelay(battleCurrentUnitAiRuntime->scriptVm);
}

void Battle_QueueUnitAiScriptWorker(void)
{
    volatile u32 encodedHandleSpill;
    u32 encodedHandle;
    u32 bb;
    if (gBattleCurrentUnitAiRuntime[0] == 0) return;
    if (gBattleCurrentUnitAiRuntime[0]->scriptFlags & 2) return;
    if (gBattleCurrentUnitAiRuntime[0]->scriptFlags & 1) return;
    if (gBattleUnitAiScriptWorkerQueueHandleStorage.queued) {
        if (CallbackQueue_IsHandlePending(*(u32 *)&gBattleUnitAiScriptWorkerQueueHandleStorage) != 0) return;
    }
    if (CallbackQueue_CountPendingEntries(0) >= 0x20) return;
    encodedHandle = CallbackQueue_Enqueue(Battle_RunUnitAiScriptWorker, 0, 0, Battle_MarkUnitAiScriptWorkerComplete);
    encodedHandleSpill = encodedHandle;
    *(u32 *)&gBattleUnitAiScriptWorkerQueueHandleStorage = encodedHandle;
}
