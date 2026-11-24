#include "types.h"

typedef struct G { u8 pad[0x254]; u32 effectSlots[32]; } G;
extern G *gWorldMap;
extern void WorldMap_ReleaseEffectSlot(u32 p);

void WorldMap_ReleaseListedEffects(void)
{
    s32 effectIndex = 0;
    u32 z = 0;
    goto cond;
body:
    WorldMap_ReleaseEffectSlot(gWorldMap->effectSlots[effectIndex]);
    gWorldMap->effectSlots[effectIndex] = z;
    effectIndex++;
cond:
    if (effectIndex < *(s32 *)((u8 *)gWorldMap + 0x2d4)) goto body;
    *(s32 *)((u8 *)gWorldMap + 0x2d4) = 0;
}
