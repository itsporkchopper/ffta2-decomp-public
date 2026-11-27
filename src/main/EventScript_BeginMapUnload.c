#include "types.h"

typedef struct { u8 b0; u8 b1; } S;

extern S *EventScript_GetSceneLoadParameters(void);
extern void Map_RequestUnload(void);
extern void EfxMapController_ReleaseResources(void);
extern void EventScript_FreeStateBuffer(void);

void EventScript_BeginMapUnload(void)
{
    S *s = EventScript_GetSceneLoadParameters();
    Map_RequestUnload();
    if (s->b1 == 0) {
        return;
    }
    EfxMapController_ReleaseResources();
    EventScript_FreeStateBuffer();
}
