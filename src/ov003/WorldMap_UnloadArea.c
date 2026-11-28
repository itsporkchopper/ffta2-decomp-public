#include "types.h"

typedef struct {
    u8 pad0[0xdc];
    void *areaMapData;
    void *nodeGraRecords;
    u8 pade4[0x160 - 0xe4];
    void *areaLabelWindow;
    u8 pad164[0x1c4 - 0x164];
    struct { u8 pad[0x10]; u32 effectHandle; } *areaVisualSlots[16];
    u8 pad204[0x8360 - 0x204];
    void *nodeRuntimeEntries;
    void *f8364;
    void *areaTexture;
    void *f836c;
    void *nodeGraPixelBuffer;
} WorldMapAreaUnloadStateView;

extern WorldMapAreaUnloadStateView *gWorldMap;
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
    if (gWorldMap->areaVisualSlots[areaVisualIndex] != 0) {
        Efx_RequestHandleRelease(gWorldMap->areaVisualSlots[areaVisualIndex]->effectHandle);
        *(u16 *)gWorldMap->areaVisualSlots[areaVisualIndex] = z;
        gWorldMap->areaVisualSlots[areaVisualIndex] = (void *)z;
    }
    areaVisualIndex++;
cond:
    if (areaVisualIndex < 0x10) goto body;
    WorldMap_ReleaseNodeStateEffects();
    if (gWorldMap->nodeRuntimeEntries != 0) {
        Mem_Free(gWorldMap->nodeRuntimeEntries);
        gWorldMap->nodeRuntimeEntries = 0;
    }
}
