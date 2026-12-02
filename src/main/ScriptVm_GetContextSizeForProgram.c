#include "script_vm.h"
s32 ScriptVm_GetContextSizeForProgram(ScriptVmProgram *program, s32 stackWordCapacity) {
    return ScriptVm_CalcContextSize(program->globalWordCount, stackWordCapacity);
}
