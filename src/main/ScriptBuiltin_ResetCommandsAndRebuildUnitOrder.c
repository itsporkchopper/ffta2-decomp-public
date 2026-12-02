#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void Battle_ResetActionCommands(u8 *self);
extern void UnitActorManager_SetUnitOrderReadinessCost(u8 *actorManager, s32 unitOrderReadinessCost);
extern s32 Battle_RebuildUnitOrderList(u8 *unitActorManager, s32 flag);
s32 ScriptBuiltin_ResetCommandsAndRebuildUnitOrder(void *vmContext, u32 functionId)
{
    ScriptVm *self = vmContext;
    Battle_ResetActionCommands((u8 *)Battle_GetContext());
    UnitActorManager_SetUnitOrderReadinessCost((u8 *)&Battle_GetContext()->actorManager, 0x32);
    self->intResult = Battle_RebuildUnitOrderList((u8 *)&Battle_GetContext()->actorManager, 1);
    return 2;
}
