#include "types.h"

extern s32 func_0203f350(u8 *a, s32 b, s32 c);

s32 SpriteAnim_SetFrame(u8 *a, s32 b)
{
    s32 r = func_0203f350(a, b, a[0x143]);
    if (r != 0) {
        return r;
    }
    return func_0203f350(a, b, 0);
}
