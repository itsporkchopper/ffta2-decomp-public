#include "script_vm.h"
s32 ScriptVm_ResumeAfterDelay(ScriptVm *vm)
{
    vm->waitFrames--;
    if (vm->waitFrames > 0) {
        return 1;
    }
    vm->waitFrames = 0;
    return ScriptVm_Run(vm);
}
