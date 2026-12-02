#include "script_vm.h"
extern void *Mem_AllocHeap6OrHeap5Tail(u32 sizeBytes);
extern void MI_CpuFill8(void *, s32, s32);
ScriptVm *ScriptVm_Create(ScriptVmProgram *program, s32 stackWordCapacity, ScriptVmNativeHandler nativeCallback) {
    s32 contextSize;
    ScriptVm *vm;
    contextSize = ScriptVm_GetContextSizeForProgram(program, stackWordCapacity);
    vm = Mem_AllocHeap6OrHeap5Tail(contextSize);
    MI_CpuFill8(vm, 0, contextSize);
    ScriptVm_BindProgram(vm, program, stackWordCapacity, nativeCallback);
    return vm;
}
