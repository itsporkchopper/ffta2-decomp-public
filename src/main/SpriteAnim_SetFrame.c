#include "types.h"

extern s32 SpriteAnim_TrySetFrame(u8 *a, s32 b, s32 c);

s32 SpriteAnim_SetFrame(u8 *a, s32 b)
{
    s32 r = SpriteAnim_TrySetFrame(a, b, a[0x143]);
    if (r != 0) {
        return r;
    }
    return SpriteAnim_TrySetFrame(a, b, 0);
}
