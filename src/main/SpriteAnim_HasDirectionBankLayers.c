#include "sprite_resource.h"
u32 SpriteAnim_HasDirectionBankLayers(SpriteAnimation *animation, u32 requestedBank)
{
    u8 selectedBank = requestedBank & 1;
    u32 slotIndex = 0;
    for (;;) {
        if (slotIndex >= SPRITE_ANIMATION_LAYER_COUNT) return 0;
        if (animation->directionLayerEntries[selectedBank][slotIndex] != SPRITE_ANIMATION_NO_LAYER) return 1;
        slotIndex++;
    }
    return 0;
}
