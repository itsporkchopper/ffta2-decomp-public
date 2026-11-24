#include "types.h"
extern void PushCommand_impl(u32, u32, u32, u32, u32);
void SND_SetMasterVolume(u32 a) { PushCommand_impl(0x17, a, 0, 0, 0); }
