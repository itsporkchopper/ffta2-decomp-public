#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void Battle_BuildUnitOrderWithDefaultCost(u32 *, u32, u32, u32);
s32 ScriptBuiltin_GetFirstOrderedUnit(void *vmContext, u32 functionId)
{
    ScriptVm *self = vmContext;
    u32 orderedUnit;
    self->intResult = Battle_GetContext()->actorManager.unk_25c8;
    if (self->intResult == 0) {
        Battle_BuildUnitOrderWithDefaultCost(&orderedUnit, 0, 1, 0);
        self->intResult = orderedUnit;
    }
    return 2;
}
