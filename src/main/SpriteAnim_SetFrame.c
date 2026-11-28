#include "types.h"

extern s32 SpriteAnim_TrySetFrame(u8 *animation, s32 commandIndex, s32 direction);

s32 SpriteAnim_SetFrame(u8 *animation, s32 commandIndex)
{
    s32 hasLayers = SpriteAnim_TrySetFrame(animation, commandIndex, animation[0x143]);
    if (hasLayers != 0) {
        return hasLayers;
    }
    return SpriteAnim_TrySetFrame(animation, commandIndex, 0);
}
