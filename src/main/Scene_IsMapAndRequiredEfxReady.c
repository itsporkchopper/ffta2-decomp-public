#include "save_data.h"

extern u8 *EventScript_GetSceneLoadParameters(void);
extern s32 Map_IsLoaded(void);
extern s32 EfxMapController_GetStatus(void);

s32 Scene_IsMapAndRequiredEfxReady(void)
{
    if (((SaveSceneLoadParameters *)(EventScript_GetSceneLoadParameters() - 4))->mapEffectResourceId != 0) {
        if (Map_IsLoaded() != 0) {
            if (EfxMapController_GetStatus() == 2) {
                return 1;
            }
        }
        return 0;
    }
    return Map_IsLoaded();
}
