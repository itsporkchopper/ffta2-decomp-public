#include "world_map_state.h"


extern WorldMapState *gWorldMap;
extern void UiObj_RequestDestroy(void *);
extern void Mem_Free(void *);
extern void UiTexture_Release(void *);
extern void Efx_RequestHandleRelease(u32);
extern void WorldMap_DestroyNodeLabel(s32);
extern void WorldMap_ReleaseNodeStateEffects(void);

void WorldMap_UnloadArea(void)
{
    s32 areaVisualIndex;
    s32 z;

    if (gWorldMap->areaLabelWindow != 0) {
        UiObj_RequestDestroy(gWorldMap->areaLabelWindow);
        gWorldMap->areaLabelWindow = 0;
    }
    if (gWorldMap->nodeGraRecords != 0) {
        Mem_Free(gWorldMap->nodeGraRecords);
        gWorldMap->nodeGraRecords = 0;
    }
    if (gWorldMap->nodeGraPixelBuffer != 0) {
        Mem_Free(gWorldMap->nodeGraPixelBuffer);
        gWorldMap->nodeGraPixelBuffer = 0;
    }
    WorldMap_DestroyNodeLabel(0);
    if (gWorldMap->areaTexture != 0) {
        UiTexture_Release(gWorldMap->areaTexture);
        gWorldMap->areaTexture = 0;
    }
    if (gWorldMap->areaMapData != 0) {
        Mem_Free(gWorldMap->areaMapData);
        gWorldMap->areaMapData = 0;
    }
    areaVisualIndex = 0;
    z = areaVisualIndex;
    goto cond;
body:
    if (gWorldMap->areaEffectSlots[areaVisualIndex] != 0) {
        Efx_RequestHandleRelease(gWorldMap->areaEffectSlots[areaVisualIndex]->effectHandle);
        *(u16 *)gWorldMap->areaEffectSlots[areaVisualIndex] = z;
        gWorldMap->areaEffectSlots[areaVisualIndex] = (void *)z;
    }
    areaVisualIndex++;
cond:
    if (areaVisualIndex < 0x10) goto body;
    WorldMap_ReleaseNodeStateEffects();
    if (gWorldMap->nodeEntries != 0) {
        Mem_Free(gWorldMap->nodeEntries);
        gWorldMap->nodeEntries = 0;
    }
}
