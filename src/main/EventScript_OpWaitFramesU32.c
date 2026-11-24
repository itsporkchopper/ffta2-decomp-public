#include "types.h"
s32 EventScript_OpWaitFramesU32(u32 *o, u8 *p) { o[2] = p[2] | (p[3] << 8) | (p[4] << 16) | (p[5] << 24); return 0x12; }
