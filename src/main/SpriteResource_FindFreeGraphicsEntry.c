#include "types.h"
typedef struct { u8 pad[0x10]; u32 textureData; u8 pad2[4]; } E;
typedef struct { u8 pad[0xfa0]; E graphicsEntries[0x190]; } C;
#pragma opt_strength_reduction off
E *SpriteResource_FindFreeGraphicsEntry(C *cache)
{
    u32 graphicsEntryIndex = 0;
    goto cond;
body:
    if (cache->graphicsEntries[graphicsEntryIndex].textureData == 0) return &cache->graphicsEntries[graphicsEntryIndex];
    graphicsEntryIndex++;
cond:
    if (graphicsEntryIndex < 0x190) goto body;
    return 0;
}
