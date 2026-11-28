#include "types.h"

extern u8 *SaveData_GetSceneLoadParameters(void);

void EventScript_SetSceneLoadParameters(u8 mapEffectResourceId, u8 mapEffectSequenceRequest, u8 c, u8 d)
{
    u8 *sceneLoadParameters = SaveData_GetSceneLoadParameters();
    sceneLoadParameters[5] = mapEffectResourceId;
    sceneLoadParameters[7] = mapEffectSequenceRequest;
    sceneLoadParameters[4] = c;
    sceneLoadParameters[6] = d;
}
