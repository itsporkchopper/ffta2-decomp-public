#include "types.h"

extern struct { u8 pad[4]; s16 f4; s16 f6; u8 f8; } data_0212ee1e;

void EventScript_SetSceneTransitionState(s16 v)
{
    data_0212ee1e.f4 = v;
}
