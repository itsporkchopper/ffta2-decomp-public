#include "types.h"
typedef struct {
    u8 pad0[0x218]; u16 stackWordCapacity; u8 pad1[2]; void *nativeCallback;
    u8 pad2[0xa4]; s32 program; u32 globals; u32 valueStack; u8 pad3[0xc]; u32 storage[1];
} S;
extern void ScriptVm_DispatchBuiltin(void);
void ScriptVm_BindProgram(S *vm, s32 program, u32 stackWordCapacity, void *nativeCallback) {
    u32 *storage = vm->storage;
    vm->program = program;
    vm->valueStack = (u32)storage;
    vm->globals = (u32)(storage + stackWordCapacity);
    vm->stackWordCapacity = stackWordCapacity;
    if (nativeCallback == 0) nativeCallback = (void *)ScriptVm_DispatchBuiltin;
    vm->nativeCallback = nativeCallback;
}
