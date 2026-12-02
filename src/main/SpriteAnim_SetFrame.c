#include "sprite_resource.h"

extern s32 SpriteAnim_TrySetFrame(SpriteAnimation *animation, s32 commandIndex, s32 direction);

s32 SpriteAnim_SetFrame(SpriteAnimation *animation, s32 commandIndex)
{
    s32 hasLayers = SpriteAnim_TrySetFrame(animation, commandIndex, animation->direction);
    if (hasLayers != 0) {
        return hasLayers;
    }
    return SpriteAnim_TrySetFrame(animation, commandIndex, 0);
}
