#include "script_vm.h"
s32 ScriptVm_CalcContextSize(s32 globalWordCount, s32 stackWordCapacity) {
    return (globalWordCount + stackWordCapacity) * 4 + sizeof(ScriptVm);
}
