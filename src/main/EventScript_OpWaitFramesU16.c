#include "types.h"
s32 EventScript_OpWaitFramesU16(u32 *o, u8 *p) { o[2] = p[2] | (p[3] << 8); return 0x12; }
