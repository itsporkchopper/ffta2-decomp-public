#include "save_data.h"

extern SaveSceneLoadParameters *SaveData_GetSceneLoadParameters(void);

void EventScript_SetSceneLoadParameters(u8 mapEffectResourceId, u8 mapEffectSequenceRequest, u8 paletteVariantSelector, u8 worldMapAreaId)
{
    SaveSceneLoadParameters *sceneLoadParameters = SaveData_GetSceneLoadParameters();
    sceneLoadParameters->mapEffectResourceId = mapEffectResourceId;
    sceneLoadParameters->mapEffectSequenceRequest = mapEffectSequenceRequest;
    sceneLoadParameters->paletteVariantSelector = paletteVariantSelector;
    sceneLoadParameters->worldMapAreaId = worldMapAreaId;
}
