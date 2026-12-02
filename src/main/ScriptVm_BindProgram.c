#include "script_vm.h"
void ScriptVm_BindProgram(ScriptVm *vm, ScriptVmProgram *program, u32 stackWordCapacity, ScriptVmNativeHandler nativeCallback) {
    s32 *storage = vm->storage;
    vm->program = program;
    vm->valueStack = storage;
    vm->globals = storage + stackWordCapacity;
    vm->stackWordCapacity = stackWordCapacity;
    if (nativeCallback == 0) nativeCallback = ScriptVm_DispatchBuiltin;
    vm->nativeCallback = nativeCallback;
}
