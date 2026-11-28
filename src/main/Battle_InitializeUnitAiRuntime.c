#include "types.h"
typedef struct { u8 pad[0xc93c]; s8 runtimeActivityCount; } BattleRuntimeActivityCountView;
typedef struct { u8 pad[0xc]; s32 (*yieldCallback)(s32); } AiInitializationWaitContextPrefixView;
typedef struct { u8 pad[0xc0]; s32 tileSearchRequest; } AiInitializationActorPrefixView;
typedef struct { s32 actingUnit; u8 sourceTileX, sourceTileY; u16 scoreRollScale; u8 gridWidthTiles, gridHeightTiles; u8 pad[2]; s32 programFileEntry, programReadBuffer, f14, scriptProgram, scriptWorkerStack, scriptVm; u8 pad2[0x7e - 0x24]; u16 programIndex; u8 pad3[0x11008 - 0x80]; u32 controlFlags; u8 tileGridBytesPrefix[1]; } UnitAiRuntimeInitializationView;
typedef struct { u32 pad[2]; u32 fl; } W;
typedef struct { u8 b0, b1, b2, b3; } E;
typedef struct { UnitAiRuntimeInitializationView *currentRuntime; UnitAiRuntimeInitializationView *initializingRuntime; } UnitAiRuntimeOwnerPointersView;
extern UnitAiRuntimeOwnerPointersView gBattleCurrentUnitAiRuntime;
extern const char gBattleUnitAiProgramPathFormatStorage[];
extern BattleRuntimeActivityCountView *Battle_GetContext(void);
extern void BattleCalc_AcquireRuntime(void *);
extern s32 BattleCalc_IsRuntimeReady(void *);
extern AiInitializationActorPrefixView *UnitActor_FindByUnit(void *, s32);
extern void Map_GetTileDimensions(u8 *, u8 *);
extern s32 Battle_AllocateTileSearchRequest(s32, s32);
extern void Battle_InitializeTileSearchRequestFromUnit(s32, s32);
extern void Battle_EnqueueTileSearchRequest(s32);
extern s32 Battle_IsTileSearchRequestQueued(s32);
extern UnitAiRuntimeInitializationView *Mem_AllocHeap5(s32);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 Rand_NextU32(s32);
extern s32 Unit_TestFlag(s32, s32);
extern s32 Unit_TestFlagSafe(s32, s32);
extern s32 Battle_HasFilteredUnitWithTable20Record204Flag(UnitAiRuntimeInitializationView *);
extern s32 UnitList_CollectUnits(s32, s32, s32 *, s32);
extern s32 Unit_GetProperty(s32, s32);
extern s32 Unit_HaveDifferentUnitFlagsBit0(s32, s32);
extern s32 Battle_ResolveUnitAiProgramIndex(s32);
extern s32 FileEntry_LoadFormattedBlocking(AiInitializationWaitContextPrefixView *, const char *, s32, void *);
extern s32 ScriptVm_GetContextSizeForProgram(s32, s32);
extern s32 Mem_AllocHeap6OrHeap5Tail(s32);
extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);
extern void Battle_ResetActionCommands(void *);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
static inline s32 chk(s32 unit)
{
    if (Unit_TestFlagSafe(unit, 0x1f) != 0 || Unit_TestFlagSafe(unit, 0x46) != 0) return 1;
    return 0;
}
void Battle_InitializeUnitAiRuntime(s32 actingUnit, AiInitializationWaitContextPrefixView *waitContext, s32 controlFlags)
{
    u8 gridWidthTiles, gridHeightTiles, searchMapWidthTiles, searchMapHeightTiles;
    s32 resourceSampleUnits[12];
    AiInitializationActorPrefixView *unitActor;
    UnitAiRuntimeInitializationView *aiRuntime;
    s32 one, runtimeTailByteCount, flag, programIndex;
    s32 i;
    s32 n;
    s32 cnt;
    s32 primaryResourceMeanAccumulator;
    BattleRuntimeActivityCountView *battleContext = Battle_GetContext();
    battleContext->runtimeActivityCount = battleContext->runtimeActivityCount + 1;
    BattleCalc_AcquireRuntime((u8 *)Battle_GetContext() + 0xc46c);
    unitActor = UnitActor_FindByUnit((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00, actingUnit);
    if (unitActor->tileSearchRequest == 0) {
        Map_GetTileDimensions(&searchMapWidthTiles, &searchMapHeightTiles);
        unitActor->tileSearchRequest = Battle_AllocateTileSearchRequest(searchMapWidthTiles, searchMapHeightTiles);
        Battle_InitializeTileSearchRequestFromUnit(unitActor->tileSearchRequest, actingUnit);
        Battle_EnqueueTileSearchRequest(unitActor->tileSearchRequest);
    }
    one = 1;
l0:
    if (Battle_IsTileSearchRequestQueued(unitActor->tileSearchRequest) != 0) {
        waitContext->yieldCallback(one);
        goto l0;
    }
    Map_GetTileDimensions(&gridWidthTiles, &gridHeightTiles);
    runtimeTailByteCount = (gridWidthTiles * gridHeightTiles - 1) * 4 + 0x10;
    aiRuntime = Mem_AllocHeap5(runtimeTailByteCount + 0x11000);
    gBattleCurrentUnitAiRuntime.initializingRuntime = aiRuntime;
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
    aiRuntime->tileGridBytesPrefix[n * 4 + 3] = Rand_NextU32(i);
    n++;
c1:
    if (n < cnt) goto l1;
    if (Unit_TestFlag(actingUnit, 0x20) != 0) aiRuntime->controlFlags &= ~1;
    flag = chk(actingUnit);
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
        if (Unit_HaveDifferentUnitFlagsBit0(resourceSampleUnits[i], actingUnit) == 0) {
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
        if (Unit_HaveDifferentUnitFlagsBit0(resourceSampleUnits[i], actingUnit) != 0) {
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
    n = (aiRuntime->scriptProgram = FileEntry_LoadFormattedBlocking(waitContext, gBattleUnitAiProgramPathFormatStorage, programIndex, &aiRuntime->programFileEntry));
    i = 0;
    cnt = ScriptVm_GetContextSizeForProgram(n, 0x1000);
    if (cnt > 0) i = cnt;
    aiRuntime->scriptVm = Mem_AllocHeap6OrHeap5Tail(i);
    goto c4;
l4:
    waitContext->yieldCallback(1);
c4:
    if (BattleCalc_IsRuntimeReady((u8 *)Battle_GetContext() + 0xc46c) == 0) goto l4;
    aiRuntime->scriptWorkerStack = Mem_AllocFromHeap(0xc, 0x1700, 4, 0);
    MI_CpuFill8((void *)aiRuntime->scriptWorkerStack, 0xff, 0x1700);
    Battle_ResetActionCommands(Battle_GetContext());
    gBattleCurrentUnitAiRuntime.initializingRuntime = 0;
    gBattleCurrentUnitAiRuntime.currentRuntime = aiRuntime;
}
