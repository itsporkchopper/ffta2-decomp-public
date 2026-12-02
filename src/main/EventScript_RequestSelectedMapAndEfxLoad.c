#include "save_data.h"

/* EventScript_GetSceneLoadParameters returns &SaveSceneLoadParameters.paletteVariantSelector, base + 4. */
typedef struct { u8 paletteVariantSelector, mapEffectResourceId, worldMapAreaId; } MapLoadRequestBytes;

extern u8 *EventScript_GetSceneLoadParameters(void);
extern void MapCursor_SetMode(s32 mode);
extern s32 EventScript_GetSelectedMapId(void);
extern void Map_RequestLoad(s32 mapId, MapLoadRequestBytes *requestBytes);
extern void EventScript_FreeStateBuffer(void);
extern void EventScript_AllocateStateBuffer(void);
extern s32 EventScript_GetStateBuffer(void);
extern void EfxMapController_InitializeLoad(s32 mapEffectResourceId, s32 externalRegionAddress);

void EventScript_RequestSelectedMapAndEfxLoad(void)
{
    u8 *sceneLoadParameters;
    MapLoadRequestBytes requestBytes;

    sceneLoadParameters = EventScript_GetSceneLoadParameters();
    MapCursor_SetMode(0);
    requestBytes.paletteVariantSelector = ((SaveSceneLoadParameters *)(sceneLoadParameters - 4))->paletteVariantSelector;
    requestBytes.mapEffectResourceId = ((SaveSceneLoadParameters *)(sceneLoadParameters - 4))->mapEffectResourceId;
    requestBytes.worldMapAreaId = ((SaveSceneLoadParameters *)(sceneLoadParameters - 4))->worldMapAreaId;
    Map_RequestLoad(EventScript_GetSelectedMapId(), &requestBytes);
    if (((SaveSceneLoadParameters *)(sceneLoadParameters - 4))->mapEffectResourceId == 0) {
        return;
    }
    EventScript_FreeStateBuffer();
    EventScript_AllocateStateBuffer();
    EfxMapController_InitializeLoad(((SaveSceneLoadParameters *)(sceneLoadParameters - 4))->mapEffectResourceId, EventScript_GetStateBuffer());
}
