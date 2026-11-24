#include "types.h"
typedef struct { u8 pad[0x210]; s32 instructionOffset; u8 pad2[0xb0]; u8 **program; } S;
extern void ScriptVm_PushArgumentsV(void *, const char *, char *);
void ScriptVm_PrepareEntryCall(S *vm, const char *fmt, ...) {
    char *argumentCursor = (char *)((u32)&fmt & ~3) + 4;
    ScriptVm_PushArgumentsV(vm, fmt, (char *)&argumentCursor);
    vm->instructionOffset = *(s32 *)((u8 *)vm->program + 0xc);
}
