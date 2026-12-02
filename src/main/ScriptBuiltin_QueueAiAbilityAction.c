#include "types.h"
#include "script_vm.h"
extern u8 gScriptBuiltinQueueAiAbilityActionArgumentFormat[];
#include "battle_action.h"
extern void Battle_QueueAiAbilityAction(UnitAiRuntime *aiContext, u32 abilityId, u32 targetTileX, u32 targetTileY);
s32 ScriptBuiltin_QueueAiAbilityAction(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 y, z, x;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinQueueAiAbilityActionArgumentFormat, &x, &y, &z);
    Battle_QueueAiAbilityAction(gBattleCurrentUnitAiRuntime[0], (u16)x, (u8)y, (u8)z);
    return 2;
}
