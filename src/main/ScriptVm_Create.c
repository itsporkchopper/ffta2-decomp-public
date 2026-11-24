#include "types.h"
extern s32 ScriptVm_GetContextSizeForProgram(s32, s32);
extern void *func_02042724(void);
extern void MI_CpuFill8(void *, s32, s32);
extern void ScriptVm_BindProgram(void *, s32, s32, s32);
void *ScriptVm_Create(s32 program, s32 stackWordCapacity, s32 nativeCallback) {
    s32 contextSize;
    void *vm;
    contextSize = ScriptVm_GetContextSizeForProgram(program, stackWordCapacity);
    vm = func_02042724();
    MI_CpuFill8(vm, 0, contextSize);
    ScriptVm_BindProgram(vm, program, stackWordCapacity, nativeCallback);
    return vm;
}
