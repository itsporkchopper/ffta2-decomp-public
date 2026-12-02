#include "types.h"
typedef struct { u8 pad[0x10]; u32 paletteData; u8 pad2[4]; } E;
typedef struct { u8 pad[0x3970]; E paletteEntries[0x2e]; } C;
#pragma opt_strength_reduction off
E *SpriteResource_FindFreePaletteEntry(C *cache)
{
    u32 paletteEntryIndex = 0;
    goto cond;
body:
    if (cache->paletteEntries[paletteEntryIndex].paletteData == 0) return &cache->paletteEntries[paletteEntryIndex];
    paletteEntryIndex++;
cond:
    if (paletteEntryIndex < 0x2e) goto body;
    return 0;
}
