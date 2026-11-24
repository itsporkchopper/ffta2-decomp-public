#include "types.h"

extern u16 gPreviousSceneState;

u16 *Scene_GetPreviousState(void)
{
    return &gPreviousSceneState;
}
