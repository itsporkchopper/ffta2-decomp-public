#include "types.h"
typedef struct { u8 pad[0x21a]; s16 waitFrames; } S;
extern s32 ScriptVm_Run(S *);
s32 ScriptVm_ResumeAfterDelay(S *vm)
{
    vm->waitFrames--;
    if (vm->waitFrames > 0) {
        return 1;
    }
    vm->waitFrames = 0;
    return ScriptVm_Run(vm);
}
