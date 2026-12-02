#include "types.h"
u32 SND_GetWaveDataCount(u8 *waveArc) { return *(u32 *)(waveArc + 0x38); }
