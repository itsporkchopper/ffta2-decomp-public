#include "types.h"
typedef struct { u8 pad[0x21a]; s16 waitFrames; } S;
extern const char data_0211c000[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
s32 ScriptBuiltin_WaitFrames(S *vm)
{
    s32 frameCount;
    ScriptVm_ReadArguments(vm, data_0211c000, &frameCount);
    vm->waitFrames = frameCount;
    return 1;
}
