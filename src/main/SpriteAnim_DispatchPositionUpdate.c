#include "types.h"

extern void SpriteAnim_UpdateInstancePositions(void *animation, s32 b);

s32 SpriteAnim_DispatchPositionUpdate(void *animation, void (*positionCallback)(void *, s32), s32 positionUpdateArgument)
{
    if (positionCallback == 0) {
        SpriteAnim_UpdateInstancePositions(animation, positionUpdateArgument);
    } else {
        positionCallback(animation, positionUpdateArgument);
    }
    return 1;
}
