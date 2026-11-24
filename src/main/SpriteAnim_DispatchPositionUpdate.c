#include "types.h"

extern void SpriteAnim_UpdateInstancePositions(void *a, s32 b);

s32 SpriteAnim_DispatchPositionUpdate(void *a, void (*f)(void *, s32), s32 c)
{
    if (f == 0) {
        SpriteAnim_UpdateInstancePositions(a, c);
    } else {
        f(a, c);
    }
    return 1;
}
