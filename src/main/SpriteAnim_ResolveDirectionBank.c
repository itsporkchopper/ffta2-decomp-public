#include "sprite_resource.h"

u32 SpriteAnim_ResolveDirectionBank(SpriteAnimation *animation, u32 requestedBank)
{
    u32 selectedBank;
    u32 slotIndex = 0;
    selectedBank = requestedBank & 1;
    for (;;) {
        if (slotIndex >= SPRITE_ANIMATION_LAYER_COUNT) {
            selectedBank = 0;
            break;
        }
        if (animation->directionLayerEntries[selectedBank][slotIndex] != SPRITE_ANIMATION_NO_LAYER) break;
        slotIndex++;
    }
    return selectedBank;
}
