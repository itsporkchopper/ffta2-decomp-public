#include "types.h"
typedef struct { u8 pad[0x21a]; s16 waitFrames; } S;
extern const char gScriptBuiltinWaitFramesArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
s32 ScriptBuiltin_WaitFrames(S *vm)
{
    s32 frameCount;
    ScriptVm_ReadArguments(vm, gScriptBuiltinWaitFramesArgumentFormat, &frameCount);
    vm->waitFrames = frameCount;
    return 1;
}
