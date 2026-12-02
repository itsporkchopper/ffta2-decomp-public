#include "battle_context.h"
#include "script_vm.h"
extern const char gScriptBuiltinHasUnitActorArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
s32 ScriptBuiltin_HasUnitActor(void *vmContext, u32 functionId)
{
    ScriptVm *self = vmContext;
    s32 unit;
    ScriptVm_ReadArguments(self, gScriptBuiltinHasUnitActorArgumentFormat, &unit);
    self->intResult = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit) != 0;
    return 2;
}
