#include "script_vm.h"
extern void MI_CpuFill8(void *, s32, s32);
void ScriptVm_ClearGlobals(ScriptVm *vm, s32 wordCount) {
    MI_CpuFill8(vm->globals, 0, wordCount * 4);
}
