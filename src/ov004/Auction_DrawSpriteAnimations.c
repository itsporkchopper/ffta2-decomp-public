#include "sprite_resource.h"
extern u32 SpriteAnim_Draw(SpriteAnimation *anim, u32 polygonId, u32 positionUpdateArgument, u32 updatePositionCallback, u32 useInstanceDepthTransform, u32 depthOffset, u32 updatePositions);
void Auction_DrawSpriteAnimations(SpriteAnimManager *animationManager) {
    SpriteAnimation *animation = animationManager->activeAnimations;
    goto cond;
body:
    SpriteAnim_Draw(animation, 0, 0, animationManager->positionUpdateCallback, 0, 0, 1);
    animation = animation->next;
cond:
    if (animation != 0) goto body;
}
