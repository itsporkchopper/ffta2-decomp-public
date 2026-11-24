#include "types.h"
u32 SND_GetWaveDataCount(u8 *o) { return *(u32 *)(o + 0x38); }
