#include "battle_context.h"
#include "script_vm.h"
extern const char gScriptBuiltinTryProcessUnitTileInteractionsArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern u32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 BattleMapObject_HasEligibleFootprintInteraction(void *, u32, u32, s32);
extern void BattleMapObject_ProcessUnitTileInteractions(void *, s32, u32, u32, void *);
s32 ScriptBuiltin_TryProcessUnitTileInteractions(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 unit;
    u32 x, y;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinTryProcessUnitTileInteractionsArgumentFormat, &unit);
    x = (u8)Unit_GetBattleSlotProperty(unit, 0x2e);
    y = (u8)Unit_GetBattleSlotProperty(unit, 0x2f);
    vmView->intResult = 0;
    if (BattleMapObject_HasEligibleFootprintInteraction(Battle_GetContext()->mapObjectManager, x, y, unit) != 0) {
        BattleContext *battleContext;
        vmView->intResult = 1;
        battleContext = Battle_GetContext();
        BattleMapObject_ProcessUnitTileInteractions(battleContext->mapObjectManager, unit, x, y, Battle_GetContext()->task);
    }
    return 2;
}
