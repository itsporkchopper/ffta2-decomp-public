#include "save_data.h"

/* EventScript_GetSceneLoadParameters returns &SaveSceneLoadParameters.paletteVariantSelector, base + 4. */

extern u8 *EventScript_GetSceneLoadParameters(void);
extern void EfxMapController_CreateInstance(void);
extern void EfxMapController_RequestSequence(s32 cmd);
extern void Battle_SetUnusedMapGraphicsRangeBounds(void);
extern void MapCursor_InitForCurrentMap(void);

void EventScript_InitializeLoadedMapAndEfx(void)
{
    u8 *sceneLoadParameters = EventScript_GetSceneLoadParameters();
    if (((SaveSceneLoadParameters *)(sceneLoadParameters - 4))->mapEffectResourceId != 0) {
        EfxMapController_CreateInstance();
        EfxMapController_RequestSequence(((SaveSceneLoadParameters *)(sceneLoadParameters - 4))->mapEffectSequenceRequest);
    }
    Battle_SetUnusedMapGraphicsRangeBounds();
    MapCursor_InitForCurrentMap();
}
