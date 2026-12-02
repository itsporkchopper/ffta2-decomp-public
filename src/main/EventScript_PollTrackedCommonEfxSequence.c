#include "types.h"

extern s32 EfxCommon_PollTrackedSequenceComplete(u8);

s32 EventScript_PollTrackedCommonEfxSequence(u32 trackingKey)
{
    return EfxCommon_PollTrackedSequenceComplete(trackingKey);
}
