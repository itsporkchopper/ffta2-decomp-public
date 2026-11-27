#include "types.h"

typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; } S;
typedef struct { u8 a, b, c; } T;

extern S *EventScript_GetSceneLoadParameters(void);
extern void MapCursor_SetMode(s32 a);
extern s32 EventScript_GetSelectedMapId(void);
extern void Map_RequestLoad(s32 a, T *t);
extern void EventScript_FreeStateBuffer(void);
extern void EventScript_AllocateStateBuffer(void);
extern s32 EventScript_GetStateBuffer(void);
extern void EfxMapController_InitializeLoad(s32 a, s32 b);

void EventScript_RequestSelectedMapAndEfxLoad(void)
{
    S *s;
    T t;

    s = EventScript_GetSceneLoadParameters();
    MapCursor_SetMode(0);
    t.a = s->b0;
    t.b = s->b1;
    t.c = s->b2;
    Map_RequestLoad(EventScript_GetSelectedMapId(), &t);
    if (s->b1 == 0) {
        return;
    }
    EventScript_FreeStateBuffer();
    EventScript_AllocateStateBuffer();
    EfxMapController_InitializeLoad(s->b1, EventScript_GetStateBuffer());
}
