#include "script_vm.h"
void ScriptVm_PrepareEntryCall(ScriptVm *vm, const char *fmt, ...) {
    char *argumentCursor = (char *)((u32)&fmt & ~3) + 4;
    ScriptVm_PushArgumentsV(vm, fmt, &argumentCursor);
    vm->instructionOffset = vm->program->entryOffset;
}
