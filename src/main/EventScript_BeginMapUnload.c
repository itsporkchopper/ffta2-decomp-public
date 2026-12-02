#include "save_data.h"

/* EventScript_GetSceneLoadParameters returns &SaveSceneLoadParameters.paletteVariantSelector, base + 4. */

extern u8 *EventScript_GetSceneLoadParameters(void);
extern void Map_RequestUnload(void);
extern void EfxMapController_ReleaseResources(void);
extern void EventScript_FreeStateBuffer(void);

void EventScript_BeginMapUnload(void)
{
    u8 *sceneLoadParameters = EventScript_GetSceneLoadParameters();
    Map_RequestUnload();
    if (((SaveSceneLoadParameters *)(sceneLoadParameters - 4))->mapEffectResourceId == 0) {
        return;
    }
    EfxMapController_ReleaseResources();
    EventScript_FreeStateBuffer();
}
