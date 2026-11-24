#include "types.h"
typedef struct { u8 pad[0x2c8]; void *globals; } S;
extern void MI_CpuFill8(void *, s32, s32);
void ScriptVm_ClearGlobals(S *vm, s32 wordCount) {
    MI_CpuFill8(vm->globals, 0, wordCount * 4);
}
