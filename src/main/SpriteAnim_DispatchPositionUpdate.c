#include "types.h"

extern void SpriteAnim_UpdateInstancePositions(void *a, s32 b);

s32 SpriteAnim_DispatchPositionUpdate(void *animation, void (*positionCallback)(void *, s32), s32 c)
{
    if (positionCallback == 0) {
        SpriteAnim_UpdateInstancePositions(animation, c);
    } else {
        positionCallback(animation, c);
    }
    return 1;
}
