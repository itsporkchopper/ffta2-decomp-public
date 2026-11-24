#include "types.h"
typedef struct { u8 pad[2]; u16 globalWordCount; } S;
extern s32 ScriptVm_CalcContextSize(s32, s32);
s32 ScriptVm_GetContextSizeForProgram(S *program, s32 stackWordCapacity) {
    return ScriptVm_CalcContextSize(program->globalWordCount, stackWordCapacity);
}
