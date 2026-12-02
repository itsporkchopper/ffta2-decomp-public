#include "world_map_state.h"

extern WorldMapState *gWorldMap;
extern void WorldMap_ReleaseEffectSlot(u32 slot);

void WorldMap_ReleaseListedEffects(void)
{
    s32 effectIndex = 0;
    u32 z = 0;
    goto cond;
body:
    WorldMap_ReleaseEffectSlot(gWorldMap->listedEffectSlots[effectIndex]);
    gWorldMap->listedEffectSlots[effectIndex] = z;
    effectIndex++;
cond:
    if (effectIndex < gWorldMap->listedEffectCount) goto body;
    gWorldMap->listedEffectCount = 0;
}
