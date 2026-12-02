#include "sprite_resource.h"

u32 SpriteAnim_GetPaletteAddress(SpriteAnimation *animation)
{
    return animation->layers[0].paletteAddress;
}
