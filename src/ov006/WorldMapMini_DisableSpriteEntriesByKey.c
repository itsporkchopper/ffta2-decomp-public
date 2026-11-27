#include "types.h"

typedef struct G {
    u8 pad[0x264];
} G;

extern G *gWorldMapMiniRuntimeState;

#pragma opt_strength_reduction off
void WorldMapMini_DisableSpriteEntriesByKey(s32 id)
{
    s32 i = 0;
    goto cond;
body:
    {
        s32 off = i * 10;
        u8 *p = i * 10 + (u8 *)gWorldMapMiniRuntimeState;
        i++;
        if (id == *(s16 *)((u8 *)gWorldMapMiniRuntimeState + off + 0x26c)) {
            *(s8 *)(p + 0x264) = 0;
        }
    }
cond:
    if (i < 0x30) goto body;
}
#pragma opt_strength_reduction reset
