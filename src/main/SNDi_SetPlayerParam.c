#include "types.h"
extern void PushCommand_impl(u32, u32, u32, u32, u32);
void SNDi_SetPlayerParam(u32 a, u32 b, u32 c, u32 d) { PushCommand_impl(6, a, b, c, d); }
