#include "battle_slot.h"
#include "battle_context.h"
#include "script_vm.h"
#include "battle_action.h"
extern const char gScriptBuiltinResolveAndPresentUnitActionArgumentFormat[];
extern void MI_CpuFill8(void *, u32, u32);
extern BattleContext *Battle_GetContext(void);
extern u8 *Unit_GetProperty(s32, s32);
extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern u8 Dir_FromDelta(s8, s8);
extern void BattleCalc_AcquireRuntime(void *);
extern s32 BattleCalc_IsRuntimeReady(void *);
extern void BattleCalc_Release(void *);
extern u32 Battle_CreateActionList(void);
extern void Battle_ResolveActionSequence(BattleActionList *, void *, BattleActionDescriptor *, s32, s32, s32, s32, s32);
extern void BattleVisual_PresentActionListAndUnitMessages(void *, u32, s32, s32);
extern void Battle_ReleaseCurrentActionList(void);
s32 ScriptBuiltin_ResolveAndPresentUnitAction(void *vm, u32 functionId)
{
    struct {
        BattleActionDescriptor descriptor;
        u8 unk_1c[0x1c];
    } actionDescriptor;
    s32 unit;
    s32 abilityArgument;
    s32 abilityId;
    s32 targetTileX;
    s32 targetTileY;
    s32 tileDisplacementRequested;
    BattleSlot *battleSlot;
    s32 deltaX, deltaY;
    MI_CpuFill8(&actionDescriptor, 0, 0x38);
    ScriptVm_ReadArguments(vm, gScriptBuiltinResolveAndPresentUnitActionArgumentFormat, &unit, &targetTileX, &targetTileY, &abilityArgument, &abilityId, &tileDisplacementRequested);
    actionDescriptor.descriptor.targetTileX = targetTileX;
    actionDescriptor.descriptor.targetTileY = targetTileY;
    actionDescriptor.descriptor.abilityId = abilityId;
    actionDescriptor.descriptor.abilityArgument = abilityArgument;
    actionDescriptor.descriptor.tileDisplacementRequested = (u16)tileDisplacementRequested;
    battleSlot = (BattleSlot *)Unit_GetProperty(unit, 1);
    deltaX = targetTileX - Unit_GetBattleSlotProperty(unit, 0x2e);
    deltaY = targetTileY - Unit_GetBattleSlotProperty(unit, 0x2f);
    battleSlot->facingDirection = Dir_FromDelta((s8)deltaX, (s8)deltaY);
    BattleCalc_AcquireRuntime((u8 *)&Battle_GetContext()->calcRuntime);
    for (;;) {
        if (BattleCalc_IsRuntimeReady((u8 *)&Battle_GetContext()->calcRuntime) != 0) break;
        Battle_GetContext()->task->yield(1);
    }
    {
        BattleContext *battleContext = Battle_GetContext();
        battleContext->currentActionList = Battle_CreateActionList();
    }
    {
        BattleContext *actionListContext = Battle_GetContext();
        BattleContext *resolutionContext = Battle_GetContext();
        u32 sourceTileX = Unit_GetBattleSlotProperty(unit, 0x2e);
        u32 sourceTileY = Unit_GetBattleSlotProperty(unit, 0x2f);
        Battle_ResolveActionSequence((BattleActionList *)actionListContext->currentActionList, resolutionContext, &actionDescriptor.descriptor, 1, unit, (u8)sourceTileX, (u8)sourceTileY, 1);
    }
    BattleCalc_Release((u8 *)&Battle_GetContext()->calcRuntime);
    {
        BattleContext *battleContext = Battle_GetContext();
        BattleContext *actionListContext = Battle_GetContext();
        BattleVisual_PresentActionListAndUnitMessages(battleContext, actionListContext->currentActionList, 0, 0);
    }
    Battle_ReleaseCurrentActionList();
    return 2;
}
