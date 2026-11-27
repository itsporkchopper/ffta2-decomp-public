#include "types.h"

typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; } S;

extern S *EventScript_GetSceneLoadParameters(void);
extern void EfxMapController_CreateInstance(void);
extern void EfxMapController_RequestSequence(s32 a);
extern void Battle_SetUnusedMapGraphicsRangeBounds(void);
extern void MapCursor_InitForCurrentMap(void);

void EventScript_InitializeLoadedMapAndEfx(void)
{
    S *s = EventScript_GetSceneLoadParameters();
    if (s->b1 != 0) {
        EfxMapController_CreateInstance();
        EfxMapController_RequestSequence(s->b3);
    }
    Battle_SetUnusedMapGraphicsRangeBounds();
    MapCursor_InitForCurrentMap();
}
