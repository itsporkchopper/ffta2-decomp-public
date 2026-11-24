#include "types.h"
s32 ScriptVm_CalcContextSize(s32 globalWordCount, s32 stackWordCapacity) {
    return (globalWordCount + stackWordCapacity) * 4 + 0x2dc;
}
