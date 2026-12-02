#include "script_vm.h"
#pragma opt_strength_reduction off
ScriptVmFunctionTask *ScriptVm_FindFreeFunctionTaskSlot(ScriptVm *vm)
{
    u32 i = 0;
    goto cond;
body:
    if (vm->functionTaskSlots[i].useCount == 0) return &vm->functionTaskSlots[i];
    i++;
cond:
    if (i < SCRIPT_VM_FUNCTION_TASK_SLOT_COUNT) goto body;
    return 0;
}
