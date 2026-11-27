#include "types.h"

extern s32 EfxCommon_PollTrackedSequenceComplete(u8);

s32 EventScript_PollTrackedCommonEfxSequence(u32 a)
{
    return EfxCommon_PollTrackedSequenceComplete(a);
}
