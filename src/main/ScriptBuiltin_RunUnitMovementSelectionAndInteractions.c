#include "battle_context.h"
#include "script_vm.h"
extern const char gScriptBuiltinRunUnitMovementSelectionAndInteractionsArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern void Battle_RequestFirstCachedOrderUnitPreviewAndWait(u32 self);
extern void Battle_SetMovementTileInteractionResult(s32 interactionsStarted);
extern s32 Battle_RunUnitMovementSelection(u8 *actorManager, s32 movingUnit, s32 b, s32 c, s32 d, s32 e, s32 f, u32 waitContext);
extern void Unit_GetTilePosition(s32 unit, u8 *tileXOut, u8 *tileYOut);
extern s32 BattleMapObject_ProcessUnitTileInteractions(u8 *mapObjectContext, s32 requestedUnit, s32 requestedTileX, s32 requestedTileY, u32 waitContext);
extern void UnitActorManager_AdjustUnitOrderReadinessCost(u8 *actorManager, s32 readinessCostDelta);
extern void Battle_RefreshUnitOrderStripAndWait(u32 taskContext);
s32 ScriptBuiltin_RunUnitMovementSelectionAndInteractions(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 unit, b, c, d, e, f;
    u8 unitTileX, unitTileY;
    BattleContext *battleContext;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinRunUnitMovementSelectionAndInteractionsArgumentFormat, &unit, &b, &c, &d, &e, &f);
    Battle_RequestFirstCachedOrderUnitPreviewAndWait((u32)Battle_GetContext()->task);
    Battle_SetMovementTileInteractionResult(0);
    battleContext = Battle_GetContext();
    vmView->intResult = Battle_RunUnitMovementSelection((u8 *)&battleContext->actorManager, unit, b, c, d, e, f, (u32)Battle_GetContext()->task);
    if (vmView->intResult != 0) {
        Unit_GetTilePosition(unit, &unitTileX, &unitTileY);
        battleContext = Battle_GetContext();
        Battle_SetMovementTileInteractionResult(BattleMapObject_ProcessUnitTileInteractions(battleContext->mapObjectManager, unit, unitTileX, unitTileY, (u32)Battle_GetContext()->task));
        UnitActorManager_AdjustUnitOrderReadinessCost((u8 *)&Battle_GetContext()->actorManager, 0x1e);
        Battle_RefreshUnitOrderStripAndWait((u32)Battle_GetContext()->task);
    }
    return 2;
}
