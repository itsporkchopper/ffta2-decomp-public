#include "types.h"
extern void PushCommand_impl(u32, u32, u32, u32, u32);
void SND_SetTrackAllocatableChannel(u32 a, u32 b, u32 c) {
    PushCommand_impl(9, a, b, c, 0);
}
