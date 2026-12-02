#include "script_vm.h"
extern u8 gScriptBuiltinIsTileInAiAbilityTileListArgumentFormat[];
#include "battle_action.h"
extern u32 Battle_IsTileInAiAbilityTileList(UnitAiRuntime *self, u32 abilityId, u32 sourceTileX, u32 sourceTileY, u32 targetTileX, u32 targetTileY);
s32 ScriptBuiltin_IsTileInAiAbilityTileList(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 abilityId, sourceTileX, sourceTileY, targetTileX, targetTileY;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinIsTileInAiAbilityTileListArgumentFormat, &abilityId, &sourceTileX, &sourceTileY, &targetTileX, &targetTileY);
    vmView->intResult = Battle_IsTileInAiAbilityTileList(gBattleCurrentUnitAiRuntime[0], (u16)abilityId, (u8)sourceTileX, (u8)sourceTileY, (u8)targetTileX, (u8)targetTileY);
    return 2;
}
