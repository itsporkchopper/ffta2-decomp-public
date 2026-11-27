#include "types.h"

extern struct { u8 pad[4]; s16 f4; u16 f6; u8 f8; } data_0212ee1e;

s16 EventScript_GetSceneTransitionState(void)
{
    return data_0212ee1e.f4;
}
