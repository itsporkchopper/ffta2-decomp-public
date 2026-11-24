#include "types.h"
extern void PushCommand_impl(u32, u32, u32, u32, u32);
void SND_UnlockChannel(u32 a, u32 b) { PushCommand_impl(0x1b, a, b, 0, 0); }
