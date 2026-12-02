#include "battle_context.h"
#include "script_vm.h"
#include "save_data.h"
#include "battle_action.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_strength_reduction off
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 UnitType_FindAbilityEntryIndex(u32 abilityId, u32 unitType);
extern u32 Unit_CalculateAbilityCost(u32 unit, u32 abilityId);
extern BattleContext *Battle_GetContext(void);
extern u32 Battle_SelectUnitCommand(u8 *battleContext, s32 actingUnit, u32 commandSelectionFlags, void *commandSelectionOut, void *selectionContext);
extern void Battle_SetUnitSelectionEnabled(s32 enabled);
extern void MapCursor_SetMode(s32 cursorMode);
extern u32 UnitActor_FindByUnit(void *actorManager, u32 unit);
extern void UnitActor_GetBattleSlotPosition(void *unitActor, u8 *tileXOut, u8 *tileYOut);
extern void *UnitActorManager_FindActorCoveringTile(UnitActorManager *manager, u32 tileX, u32 tileY);
extern u32 UnitActor_GetUnit(UnitActor *actor);
extern void SaveData_SetByteVariable(u32 variableId, u32 value);
extern s32 Obj_RunDismissibleMessagePrompt(u32 messageId, s32 menuCueSelector, u32 yieldContext);
extern void BattleVisual_RunUnitPairScriptSequence(u8 *battleContext, u32 presentationTask, u32 actingUnit, u32 pairedUnit, u32 useTypeResetScript);
extern void BattleCalc_AcquireRuntime(void *);
extern s32 BattleCalc_IsRuntimeReady(void *);
extern void BattleCalc_Release(void *);
extern u32 Battle_RunAbilityTargetSelection(void *actionCommand, u8 *battleContext, u32 actingUnit, u32 footprintTargetMode, void *commandSelection, void *selectionContext, u32 forceBasicDirectionSelection, u32 inputPolicyUnit);
extern void UiWindow_AdvanceCurrentTextRequest(void);
extern void MsgGroup_Unload(s32 messageGroupId);
extern void UnitActor_CopyDirectionAndPlacementToBattleSlot(u32);
extern s32 Unit_FindAdjacentGeneratedReplacementTarget(s32);
extern void Unit_GetReplacementChanceAndStockRecordId(s32, u8 *, u8 *);
extern s32 Battle_HasUnitPlacementCapacity(s32 capacityLimit);
extern void Unit_CommitPendingSaveFlag(void *unit);
extern u32 Rand_NextU32(u32 a);
extern u32 BattleVisual_ReplaceUnitWithGeneratedUnit(u8 *battleContext, u32 presentationTask, u32 replacementTargetUnit, u32 generationSourceUnit);
extern void Battle_RefreshCurrentUnitOrderStrip(s32);
extern void Battle_RefreshCurrentUnitStripAndWait(s32 yieldContext);
extern void Battle_RequestFirstCachedOrderUnitPreviewAndWait(u32 yieldContext);
extern void Battle_EnableCursorHeightWindow(void);
extern void Battle_DisableCursorHeightWindow(void);
extern s32 Battle_UsesAutomaticUnitCommandInput(u32 unit);
extern void Battle_LoadCommandMessageGroupAndWait(u32 yieldContext);
extern void UiWindow_SetAbilityTextRequest(s32 unused, s32 abilityId, s32 resetTextRequest);
extern void Mem_Free(void *allocation);
extern void Battle_CancelTileSearchRequest(void *request);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk();
extern u32 Battle_SelectHighestPriorityCommandLoopUnit(void);
extern void Battle_ClearUnitAdjacencyTileFlags(void);
extern void UnitActor_RequestStatusIconFadeOut(void);
extern s32 UnitActor_IsStatusIconFadeComplete(void);
extern u32 Battle_CreateActionList(void);
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
extern void Battle_SetUnitActionOrTransitionFlag(s32);
extern void UnitActorManager_AdjustUnitOrderReadinessCost(u8 *actorManager, s32 readinessCostDelta);
extern u32 Unit_GetNthWeapon(u32 unit, u32 weaponIndex);
extern s32 Battle_HasWeaponAttackAreaExpansion(s32 unit, s32 abilityId, s32 weaponItemId);
extern s32 Battle_ShouldDuplicateWeaponActionCommands(s32 unit, s32 abilityId, s32 weaponItemId);
extern u32 BattleScript_CallCommandLoopHook(void *scriptRuntime, u32 unit);
extern void Unit_SetFlag(u32 unit, u32 flagIndex, u32 flagValue);
extern void Battle_ResolveActionSequence(BattleActionList *, void *, BattleActionDescriptor *, s32, s32, s32, s32, s32);
extern void UnitActor_GetRenderPositionByUnit(u32 unit, s16 *renderPositionOut);
extern void Battle_StartFourPointCameraMove(s32 destinationViewX, s32 destinationViewY, s32 stepCount);
extern s32 Battle_GetCameraMoveState(void);
extern s32 MenuGraphics_GetSelectedUnit(void);
extern s32 MenuGraphics_PollUnitResourceSlotCleanup(u32 unit);
extern void BattleVisual_PresentActionListAndUnitMessages(void *, u32, s32, s32);
extern void Battle_RunPostActionScriptAndEffects(void);
extern void UnitActorManager_QueueStateAnimationTransitions(void *, s32, s32);
extern s32 Unit_IsEligibleForCurrentOrderSelection(u32);
extern void UnitActor_RequestStatusIconSelectionRebuild(void);
extern void UnitActor_RequestStatusIconFadeIn(void);
extern s32 UnitActor_AreAllQueuesEmpty(u8 *);
extern void Battle_ReleaseActionList(BattleActionList *);
extern const char gScriptBuiltinRunUnitCommandLoopArgumentFormat[];
extern const char gBattleUnitCommandLoopEmptyArgumentFormat[];

typedef struct { u32 abilityId, abilityEntryIndex; u8 selectionKind; u8 p9[3]; u32 selectionArgument; } BattleCommandSelectionView;
typedef struct { u32 battleSlot, selectionFlags, choiceArgument; u16 primaryCostBudget, alternateCostBudget; u32 choiceTypeIndex : 6; u32 resetChoiceState : 1; } T;

#define WAIT(x) (Battle_GetContext()->task->yield(x))
#define CAT2(a, b) a##b
#define CAT(a, b) CAT2(a, b)
#define WAITWHILE(cond) goto CAT(wc, __LINE__); CAT(wb, __LINE__): WAIT(r4); CAT(wc, __LINE__): if (cond) goto CAT(wb, __LINE__);

static inline s32 chk(u32 unit)
{
    return (Unit_GetProperty(unit, 8) & 0x20) != 0;
}
static inline s32 ge(u32 chanceThreshold, u32 rollValue)
{
    return chanceThreshold >= rollValue;
}

s32 ScriptBuiltin_RunUnitCommandLoop(void *vmContext, u32 functionId)
{
    ScriptVm *scriptVm = vmContext;
    u32 commandSelectionFlags;
    u32 originalUnit;
    u8 commandId;
    u32 targetSelectionResult;
    s32 r6;
    s32 actionCommandCount;
    u32 useFixedAbility276;
    u32 retryCommandSelection;
    u32 actingUnit;
    s32 r8;
    T selectionContext;
    u8 replacementChance;
    s32 r9;
    BattleActionDescriptor actionCommands[6];
    u32 sourceTileX;
    s16 originalUnitRenderPosition[2];
    u8 sourceTileY;
    u32 r4;
    u8 replacementStockRecordId;
    BattleCommandSelectionView commandSelections[2];
    T chainedSelectionContext;
    u8 *nextCommandSelection;
    s32 r10;
    s32 r11;
    MI_CpuFill8(actionCommands, 0, 0xa8);
    ScriptVm_ReadArguments(scriptVm, gScriptBuiltinRunUnitCommandLoopArgumentFormat, &actingUnit, &commandSelectionFlags, &useFixedAbility276);
    originalUnit = actingUnit;
    MI_CpuFill8(&selectionContext, 0, 0x14);
    selectionContext.resetChoiceState = 1;
    selectionContext.choiceTypeIndex = 0;
top:
    r6 = 0;
    actionCommandCount = r6;
    MI_CpuFill8(&commandSelections[0], r6, 0x10);
    commandId = r6;
    selectionContext.primaryCostBudget = Unit_GetProperty(actingUnit, 0x1f);
    selectionContext.alternateCostBudget = Unit_GetProperty(actingUnit, 0x1d);
    if (useFixedAbility276 == 0) {
        Battle_GetContext()->battleFlags &= ~0x40000000;
        scriptVm->intResult = Battle_SelectUnitCommand((u8 *)Battle_GetContext(), actingUnit, commandSelectionFlags, &commandSelections[0], &selectionContext);
    } else {
        commandSelections[0].abilityId = 0x276;
        commandSelections[0].abilityEntryIndex = (u16)UnitType_FindAbilityEntryIndex(0x276, 0x82);
        Battle_GetContext()->battleFlags |= 0x40000000;
        actionCommands[0].reflectionDisabled = 1;
        actionCommands[0].unk_02_bit11 = 1;
        commandId = 0xc;
        r6 = 1;
        scriptVm->intResult = 0x80000276;
    }
    if (scriptVm->intResult & 0x80000000) goto e78;
    Battle_SetUnitSelectionEnabled(0);
    if ((scriptVm->intResult & 0x8000000) == 0) goto fin;
    switch (scriptVm->intResult & 0xff) {
    case 1: case 2: case 3: case 4:
        MI_CpuFill8(&commandSelections[0], 0, 0x10);
        commandSelections[0].abilityEntryIndex = 0;
        commandSelections[0].abilityId = 0x31f;
        commandId = scriptVm->intResult & 0xff;
        break;
    case 5:
        MI_CpuFill8(&commandSelections[0], 0, 0x10);
        commandSelections[0].abilityId = 0x39;
        commandSelections[0].abilityEntryIndex = (u16)UnitType_FindAbilityEntryIndex(0x39, 3);
        commandId = scriptVm->intResult;
        commandId &= 0xff;
        scriptVm->intResult = 0x80000000;
        break;
    case 6:
        MI_CpuFill8(&commandSelections[0], 0, 0x10);
        commandSelections[0].abilityId = 0xc1;
        commandSelections[0].abilityEntryIndex = (u16)UnitType_FindAbilityEntryIndex(0xc1, 0x1d);
        commandId = scriptVm->intResult;
        commandId &= 0xff;
        scriptVm->intResult = 0x80000000;
        break;
    case 7:
        MI_CpuFill8(&commandSelections[0], 0, 0x10);
        commandSelections[0].abilityId = 0xd9;
        commandSelections[0].abilityEntryIndex = (u16)UnitType_FindAbilityEntryIndex(0xd9, 0x1b);
        commandId = scriptVm->intResult;
        commandId &= 0xff;
        scriptVm->intResult = 0x80000000;
        break;
    case 8:
        MI_CpuFill8(&commandSelections[0], 0, 0x10);
        commandSelections[0].abilityId = 0xf9;
        commandSelections[0].abilityEntryIndex = (u16)UnitType_FindAbilityEntryIndex(0xf9, 0x20);
        commandId = scriptVm->intResult;
        commandId &= 0xff;
        scriptVm->intResult = 0x80000000;
        break;
    case 9:
        MI_CpuFill8(&commandSelections[0], 0, 0x10);
        commandSelections[0].abilityId = 0xbc;
        commandSelections[0].abilityEntryIndex = (u16)UnitType_FindAbilityEntryIndex(0xbc, 0x14);
        commandId = scriptVm->intResult;
        commandId &= 0xff;
        scriptVm->intResult = 0x80000000;
        break;
    case 10:
        MI_CpuFill8(&commandSelections[0], 0, 0x10);
        commandSelections[0].abilityId = 0x3d;
        commandSelections[0].abilityEntryIndex = (u16)UnitType_FindAbilityEntryIndex(0x3d, 3);
        commandId = scriptVm->intResult;
        commandId &= 0xff;
        scriptVm->intResult = 0x80000000;
        break;
    case 12:
        MapCursor_SetMode(0);
        MI_CpuFill8(&commandSelections[0], 0, 0x10);
        commandSelections[0].abilityId = 0x70;
        commandSelections[0].abilityEntryIndex = (u16)UnitType_FindAbilityEntryIndex(0x70, 0xa);
        UnitActor_GetBattleSlotPosition((void *)UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, actingUnit), &actionCommands[0].targetTileX, &actionCommands[0].targetTileY);
        commandId = scriptVm->intResult & 0xff;
        Battle_GetContext()->battleFlags |= 0x20000000;
        actionCommands[0].commandId = commandId;
        actionCommands[0].reflectionDisabled = 1;
        scriptVm->intResult = 0x80000000;
        SaveData_SetByteVariable(0x173, 0);
        break;
    case 13:
        if (Obj_RunDismissibleMessagePrompt(0x90b3, -1, (u32)Battle_GetContext()->task) != 0) goto top;
        BattleVisual_RunUnitPairScriptSequence((u8 *)Battle_GetContext(), (u32)Battle_GetContext()->task, actingUnit, 0, 1);
        scriptVm->intResult = 0x80000000;
        return 2;
    case 14:
        BattleCalc_AcquireRuntime((u8 *)&Battle_GetContext()->calcRuntime);
        r4 = 1;
        WAITWHILE(BattleCalc_IsRuntimeReady((u8 *)&Battle_GetContext()->calcRuntime) == 0)
        MI_CpuFill8(&commandSelections[0], 0, 0x10);
        r4 = actingUnit;
        r4 = Battle_RunAbilityTargetSelection(&actionCommands[0], (u8 *)Battle_GetContext(), r4, 0, &commandSelections[0], &selectionContext, 1, r4);
        UiWindow_AdvanceCurrentTextRequest();
        MsgGroup_Unload(0x2f);
        MsgGroup_Unload(0x1e);
        MsgGroup_Unload(0x1f);
        BattleCalc_Release((u8 *)&Battle_GetContext()->calcRuntime);
        if (r4 == 0) goto top;
        {
            u8 *pairScriptBattleContext = (u8 *)Battle_GetContext();
            BattleContext *taskContext = Battle_GetContext();
            UnitActor *targetActor = UnitActorManager_FindActorCoveringTile(&Battle_GetContext()->actorManager, actionCommands[0].targetTileX, actionCommands[0].targetTileY);
            BattleVisual_RunUnitPairScriptSequence(pairScriptBattleContext, (u32)taskContext->task, actingUnit, UnitActor_GetUnit(targetActor), 0);
        }
        scriptVm->intResult = 0x80000000;
        return 2;
    case 15:
        UnitActor_CopyDirectionAndPlacementToBattleSlot(actingUnit);
        r4 = Unit_FindAdjacentGeneratedReplacementTarget(actingUnit);
        Unit_GetReplacementChanceAndStockRecordId(r4, &replacementChance, &replacementStockRecordId);
        if (Battle_HasUnitPlacementCapacity(-1) != 0) {
            u32 replacementRollSource = Rand_NextU32(0);
            if (ge(replacementChance, replacementRollSource % 99 + 1)) goto c15;
        }
        Unit_CommitPendingSaveFlag((void *)r4);
        return 2;
c15:
        scriptVm->intResult = 0x8000031f;
        commandSelections[0].abilityId = 0x31f;
        commandSelections[0].abilityEntryIndex = 0;
        UnitActor_GetBattleSlotPosition((void *)UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, actingUnit), &actionCommands[0].targetTileX, &actionCommands[0].targetTileY);
        MapCursor_SetMode(0);
        r6 = (u32)(u8 *)Battle_GetContext();
        actingUnit = BattleVisual_ReplaceUnitWithGeneratedUnit((u8 *)r6, (u32)Battle_GetContext()->task, r4, actingUnit);
        Battle_GetContext()->currentUnit = actingUnit;
        Battle_RefreshCurrentUnitOrderStrip(1);
        Battle_RefreshCurrentUnitStripAndWait((u32)Battle_GetContext()->task);
        Battle_RequestFirstCachedOrderUnitPreviewAndWait((u32)Battle_GetContext()->task);
        r6 = 1;
        goto e78;
    default:
        return 2;
    }
e78:
    BattleCalc_AcquireRuntime((u8 *)&Battle_GetContext()->calcRuntime);
    r8 = 0;
    r4 = 1;
    for (;;) {
        if (BattleCalc_IsRuntimeReady((u8 *)&Battle_GetContext()->calcRuntime) != 0) break;
        WAIT(r4);
        r8++;
    }
    if (commandSelections[0].selectionKind != 0) Battle_GetContext()->calcRuntime.selectionArgument = commandSelections[0].selectionArgument;
    if (r6 != 0 || commandId == 0xc || chk(actingUnit)) {
        *(BattleCommandSelectionView *)&actionCommands[0].abilityId = *(BattleCommandSelectionView *)&commandSelections[0];
        targetSelectionResult = 1;
        actionCommands[0].unk_02_bit0 = 0;
        goto l82c8;
    }
    Battle_EnableCursorHeightWindow();
    if (Battle_UsesAutomaticUnitCommandInput(actingUnit) != 0) Battle_LoadCommandMessageGroupAndWait((u32)Battle_GetContext()->task);
    for (;;) {
        retryCommandSelection = 0;
        r6 = (u32)&actionCommands[actionCommandCount];
        MI_CpuFill8((void *)r6, 0, 0x1c);
        if (Battle_UsesAutomaticUnitCommandInput(actingUnit) != 0) {
            u32 selectionKind = ((u8 (*)[16])((u8 *)commandSelections + 8))[actionCommandCount][0];
            if (selectionKind == 9) UiWindow_SetAbilityTextRequest(0, 0x139, 1);
            else if (selectionKind == 2) UiWindow_SetAbilityTextRequest(0, 0x95, 1);
            else UiWindow_SetAbilityTextRequest(0, commandSelections[actionCommandCount].abilityId, 1);
        }
        r4 = actingUnit;
        targetSelectionResult = Battle_RunAbilityTargetSelection((void *)r6, (u8 *)Battle_GetContext(), r4, commandId, &commandSelections[actionCommandCount], &selectionContext, 0, r4);
        if (commandId == 0) {
            ((BattleActionDescriptor *)r6)->unk_02_bit0 = 1;
        } else if (commandId == 4) {
            BattleActionDescriptor *previousActionCommand = &actionCommands[actionCommandCount];
            previousActionCommand->unk_02_bit0 = 0;
            actionCommandCount++;
            actionCommands[actionCommandCount] = *previousActionCommand;
            actionCommands[actionCommandCount].unk_02_bit0 = 0;
            actionCommands[0].unk_02_bit2 = 1;
        }
        if (actionCommandCount == 0 && targetSelectionResult != 0 && ((u8 (*)[16])((u8 *)commandSelections + 8))[actionCommandCount][0] == 9) {
            actionCommandCount++;
            r8 = (u32)&actionCommands[actionCommandCount];
            MI_CpuFill8((void *)r8, 0, 0x1c);
            nextCommandSelection = (u8 *)&commandSelections[actionCommandCount];
            MI_CpuFill8(nextCommandSelection, 0, 0x10);
            chainedSelectionContext = selectionContext;
            r6 = (actionCommandCount - 1) * 0x1c;
            chainedSelectionContext.choiceTypeIndex = 6;
            r4 = Unit_GetProperty(actingUnit, 0x1f);
            {
                s32 primaryBudgetAfterCost = r4 - Unit_CalculateAbilityCost(actingUnit, (u16)*(u32 *)((u8 *)&actionCommands->abilityId + r6));
                if (primaryBudgetAfterCost < 0) primaryBudgetAfterCost = 0;
                chainedSelectionContext.primaryCostBudget = primaryBudgetAfterCost;
            }
            r4 = Unit_GetProperty(actingUnit, 0x1d);
            {
                s32 alternateBudgetAfterCost = r4 - Unit_CalculateAbilityCost(actingUnit, (u16)*(u32 *)((u8 *)&actionCommands->abilityId + r6));
                if (alternateBudgetAfterCost < 0) alternateBudgetAfterCost = 0;
                chainedSelectionContext.alternateCostBudget = alternateBudgetAfterCost;
            }
            r4 = actionCommandCount * 0x1c;
            goto l18c;
l18c:
            r6 = 0;
            if (Battle_SelectUnitCommand((u8 *)Battle_GetContext(), actingUnit, commandSelectionFlags, nextCommandSelection, &chainedSelectionContext) == 0x20000000) {
                retryCommandSelection = 1;
                actionCommandCount--;
                goto f230;
            }
            MI_CpuFill8((u8 *)actionCommands + r4, r6, 0x1c);
            r9 = actingUnit;
            {
                u32 chainedTargetSelectionResult;
                chainedTargetSelectionResult = Battle_RunAbilityTargetSelection((u8 *)actionCommands + r4, (u8 *)Battle_GetContext(), r9, commandId, &commandSelections[actionCommandCount], &selectionContext, 0, r9);
                if (commandId == 0) ((BattleActionDescriptor *)r8)->unk_02_bit0 = 1;
                if (chainedTargetSelectionResult == 0) r6 = 1;
            }
            if (r6 != 0) goto l18c;
        }
f230:
        if (retryCommandSelection == 0) break;
    }
    if (targetSelectionResult != 0) {
        UiWindow_SetAbilityTextRequest(0, 0, 1);
        UiWindow_AdvanceCurrentTextRequest();
        MsgGroup_Unload(0x2f);
        MsgGroup_Unload(0x1e);
        MsgGroup_Unload(0x1f);
    } else {
        UnitActor_GetRenderPositionByUnit(originalUnit, originalUnitRenderPosition);
        Battle_StartFourPointCameraMove(originalUnitRenderPosition[0] - 0x80, originalUnitRenderPosition[1] - 0x78, 0x10);
        r4 = 1;
        WAITWHILE(Battle_GetCameraMoveState() != 0)
    }
l82c8:
    Battle_DisableCursorHeightWindow();
    if (targetSelectionResult != 0) {
        r6 = 0;
        BattleCalc_Release((u8 *)&Battle_GetContext()->calcRuntime);
        r4 = 1;
        goto wcond;
wbody:
        if (r6 > 0x1000) goto wend;
        WAIT(r4);
        r6++;
wcond:
        if (MenuGraphics_PollUnitResourceSlotCleanup(MenuGraphics_GetSelectedUnit()) == 0) goto wbody;
wend:
        BattleCalc_AcquireRuntime((u8 *)&Battle_GetContext()->calcRuntime);
        r4 = 1;
        WAITWHILE(BattleCalc_IsRuntimeReady((u8 *)&Battle_GetContext()->calcRuntime) == 0)
        if (!chk(actingUnit)) {
            UnitActor *actingUnitActor = (UnitActor *)UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, actingUnit);
            UnitActor_CopyDirectionAndPlacementToBattleSlot(actingUnit);
            UnitActor_CopyDirectionAndPlacementToBattleSlot(originalUnit);
            if (actingUnitActor != 0 && actingUnitActor->tileSearchRequest != 0) {
                Battle_CancelTileSearchRequest(actingUnitActor->tileSearchRequest);
                Mem_Free(actingUnitActor->tileSearchRequest);
                actingUnitActor->tileSearchRequest = 0;
            }
            UnitActor_CopyDirectionAndPlacementToBattleSlot(actingUnit);
            sourceTileX = (u8)(actingUnitActor->worldX / 32);
            sourceTileY = (u8)(actingUnitActor->worldZ / 32);
        }
        actionCommandCount++;
        if (commandId == 0) {
            r4 = SaveData_GetSecondaryBlockThunk()->lastRecordedUnitCommandAbilityId;
            SaveData_GetSecondaryBlockThunk()->previousRecordedUnitCommandAbilityId = r4;
            {
                u32 firstSelectionKind = (u8)actionCommands[0].selectionKind;
                if (firstSelectionKind == 5 || firstSelectionKind == 9) SaveData_GetSecondaryBlockThunk()->lastRecordedUnitCommandAbilityId = 0x139;
                else if (firstSelectionKind == 2) SaveData_GetSecondaryBlockThunk()->lastRecordedUnitCommandAbilityId = 0x95;
                else {
                    r4 = actionCommands[0].abilityId;
                    SaveData_GetSecondaryBlockThunk()->lastRecordedUnitCommandAbilityId = r4;
                }
            }
        }
        if (commandId == 0xc) Battle_ClearUnitAdjacencyTileFlags();
        UnitActor_RequestStatusIconFadeOut();
        WAIT(1);
        Battle_RequestFirstCachedOrderUnitPreviewAndWait((u32)Battle_GetContext()->task);
        r4 = 1;
        WAITWHILE(UnitActor_IsStatusIconFadeComplete() == 0)
        ScriptVm_PushArguments(Battle_GetContext()->battleScriptVm, gBattleUnitCommandLoopEmptyArgumentFormat);
        ScriptVm_CallFunction(Battle_GetContext()->battleScriptVm, 2, 1);
        r4 = (u32)(u8 *)Battle_GetContext();
        *(u32 *)((u8 *)r4 + 0xc91c) = Battle_CreateActionList();
        MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
        ScriptVm_ClearGlobals(Battle_GetContext()->calcRuntime.vm, 0x10);
        Battle_SetUnitActionOrTransitionFlag(1);
        UnitActorManager_AdjustUnitOrderReadinessCost((u8 *)&Battle_GetContext()->actorManager, 0x14);
        if (commandId == 0) {
            if (Battle_HasWeaponAttackAreaExpansion(actingUnit, (u16)actionCommands[0].abilityId, Unit_GetNthWeapon(actingUnit, 0)) != 0 ||
                Battle_ShouldDuplicateWeaponActionCommands(actingUnit, (u16)actionCommands[0].abilityId, Unit_GetNthWeapon(actingUnit, 0)) != 0)
                actionCommands[0].unk_02_bit2 = 1;
            if (Battle_ShouldDuplicateWeaponActionCommands(actingUnit, (u16)actionCommands[0].abilityId, Unit_GetNthWeapon(actingUnit, 0)) != 0) {
                r11 = 0;
                goto cp1c;
cp1b:
                r10 = (u32)&actionCommands[r11];
                r8 = (u32)&actionCommands[actionCommandCount + r11];
                *(BattleActionDescriptor *)r8 = *(BattleActionDescriptor *)r10;
                r11++;
                ((BattleActionDescriptor *)r8)->unk_02_bit2 = 1;
                ((BattleActionDescriptor *)r10)->unk_02_bit2 = 1;
cp1c:
                if (r11 < actionCommandCount) goto cp1b;
                actionCommandCount = actionCommandCount << 1;
                r11 = 1;
                goto cp2c;
cp2b:
                actionCommands[r11].reusePreviousActionTargets = 1;
                r11++;
cp2c:
                if (r11 < actionCommandCount) goto cp2b;
            }
        }
        if (chk(actingUnit)) {
            UnitActor *actingUnitActor;
            actingUnit = Battle_SelectHighestPriorityCommandLoopUnit();
            actingUnitActor = (UnitActor *)UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, actingUnit);
            sourceTileX = (u8)(actingUnitActor->worldX / 32);
            sourceTileY = (u8)(actingUnitActor->worldZ / 32);
            actionCommands[0].targetTileX = sourceTileX;
            actionCommands[0].targetTileY = sourceTileY;
            actionCommands[0].commandId = (u8)commandId;
        }
        if (commandId != 0 && commandId < 0xc) {
            if (BattleScript_CallCommandLoopHook((u8 *)&Battle_GetContext()->calcRuntime.lawRuntime, actingUnit) != 0) Battle_GetContext()->battleFlags |= 8;
        }
        if (commandId != 0) actionCommands[0].unk_02_bit13 = 1;
        if (commandSelections[0].selectionKind != 0) Battle_GetContext()->calcRuntime.selectionArgument = commandSelections[0].selectionArgument;
        r4 = (u32)(u8 *)Battle_GetContext();
        Battle_ResolveActionSequence((BattleActionList *)*(u32 *)((u8 *)r4 + 0xc91c), (u8 *)Battle_GetContext(), actionCommands, actionCommandCount, actingUnit, sourceTileX, sourceTileY, 0);
        if (!chk(originalUnit) && commandId == 0) {
            if ((u16)actionCommands[0].abilityId == 0x31f) {
                Unit_SetFlag(actingUnit, 0x31, 0);
                Unit_SetFlag(actingUnit, 0x32, 0);
                Unit_SetFlag(actingUnit, 0x33, 0);
                Unit_SetFlag(actingUnit, 0x34, 0);
            }
        }
        r11 = 0;
        goto fc;
fb:
        if (((u8 (*)[16])((u8 *)commandSelections + 8))[r11][0] == 0xa) {
            ((BattleActionList *)Battle_GetContext()->currentActionList)->presentationUnit = originalUnit;
            goto fe;
        }
        r11++;
fc:
        if (r11 < actionCommandCount) goto fb;
fe:
        WAIT(1);
        Battle_SetUnitActionOrTransitionFlag(0);
    }
    BattleCalc_Release((u8 *)&Battle_GetContext()->calcRuntime);
    if (targetSelectionResult == 0) goto top;
    r4 = (u32)(u8 *)Battle_GetContext();
    BattleVisual_PresentActionListAndUnitMessages((void *)r4, Battle_GetContext()->currentActionList, 0, 1);
    Battle_RunPostActionScriptAndEffects();
    UnitActorManager_QueueStateAnimationTransitions((u8 *)&Battle_GetContext()->actorManager, 0, 0);
    if (Unit_IsEligibleForCurrentOrderSelection(originalUnit) == 0) {
        Battle_GetContext()->currentUnit = 0;
    } else if (originalUnit != actingUnit) {
        Battle_GetContext()->currentUnit = originalUnit;
        Battle_RefreshCurrentUnitOrderStrip(0);
        Battle_RefreshCurrentUnitStripAndWait((u32)Battle_GetContext()->task);
        Battle_RequestFirstCachedOrderUnitPreviewAndWait((u32)Battle_GetContext()->task);
    }
    UnitActor_RequestStatusIconSelectionRebuild();
    UnitActor_RequestStatusIconFadeIn();
    UnitActorManager_QueueStateAnimationTransitions((u8 *)&Battle_GetContext()->actorManager, 0, 0);
    commandId = 1;
    r4 = commandId;
    for (;;) {
        u8 *battleContextForQueueWait = (u8 *)Battle_GetContext();
        s32 allActorQueuesEmpty;
        if (battleContextForQueueWait == 0) allActorQueuesEmpty = commandId; else allActorQueuesEmpty = UnitActor_AreAllQueuesEmpty((u8 *)&Battle_GetContext()->actorManager);
        if (allActorQueuesEmpty != 0) break;
        WAIT(r4);
    }
fin:
    if (Battle_GetContext()->currentActionList != 0) Battle_ReleaseActionList((BattleActionList *)Battle_GetContext()->currentActionList);
    Battle_GetContext()->currentActionList = 0;
    Battle_GetContext()->battleFlags &= ~0x60000000;
    return 2;
}
