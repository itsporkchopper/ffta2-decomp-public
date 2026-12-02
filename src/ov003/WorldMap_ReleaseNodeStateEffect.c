#include "world_map_state.h"

extern WorldMapState *gWorldMap;
extern void Efx_RequestHandleRelease(u32 handle);

void WorldMap_ReleaseNodeStateEffect(u32 i)
{
    WorldMapEffectSlot *effectSlot = gWorldMap->nodeStateEffectSlots[i];
    if (effectSlot != 0) {
        Efx_RequestHandleRelease(effectSlot->effectHandle);
        effectSlot->active = 0;
        gWorldMap->nodeStateEffectSlots[i] = 0;
    }
    gWorldMap->cachedNodeStates[i] = 0;
}
