#include "types.h"

typedef struct { u8 b0; u8 b1; } S;

extern S *EventScript_GetSceneLoadParameters(void);
extern s32 Map_IsLoaded(void);
extern s32 EfxMapController_GetStatus(void);

s32 Scene_IsMapAndRequiredEfxReady(void)
{
    if (EventScript_GetSceneLoadParameters()->b1 != 0) {
        if (Map_IsLoaded() != 0) {
            if (EfxMapController_GetStatus() == 2) {
                return 1;
            }
        }
        return 0;
    }
    return Map_IsLoaded();
}
