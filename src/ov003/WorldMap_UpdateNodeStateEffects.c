#include "world_map_state.h"
#pragma opt_strength_reduction off

extern WorldMapState *gWorldMap;
extern void WorldMap_UpdateNodeStateEffect(u32 nodeIndex, s32 localNodeIndex, s32 nonzeroStateUpdatesEnabled, s32 *stateChangeSoundPlayed, s32 *pendingStateSoundPlayed);

void WorldMap_UpdateNodeStateEffects(s32 nonzeroStateUpdatesEnabled)
{
    s32 soundPlayedFlags[2];
    s32 i = 0;
    s32 n;
    WorldMapNodeEntry *nodeEntries;
    soundPlayedFlags[1] = 0;
    soundPlayedFlags[0] = 0;
    n = gWorldMap->nodeCount;
    nodeEntries = gWorldMap->nodeEntries;
    goto test;
body:
    WorldMap_UpdateNodeStateEffect(nodeEntries[i].nodeIndex, i, nonzeroStateUpdatesEnabled, &soundPlayedFlags[1], &soundPlayedFlags[0]);
    {
        WorldMapEffectSlot *effectSlot = gWorldMap->nodeStateEffectSlots[i];
        if (effectSlot != 0) {
            effectSlot->scale = 0x1000;
            effectSlot->spriteAlphaMultiplier = gWorldMap->areaViewOpacity;
        }
    }
    i++;
test:
    if (i < n) goto body;
}
#pragma opt_strength_reduction reset
