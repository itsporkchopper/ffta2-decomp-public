#include "sprite_resource.h"

extern void *List_Remove(void *listHead, void *node);
extern void SpriteAnim_ReleaseLayer(void *manager, SpriteAnimation *animation, s32 layerIndex);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);

void SpriteAnim_Release(SpriteAnimManager *manager, SpriteAnimation *animation)
{
    s32 layerIndex;
    animation->referenceCount = animation->referenceCount - 1;
    if (animation->referenceCount > 0) return;
    manager->activeAnimations = List_Remove(manager->activeAnimations, animation);
    layerIndex = 0;
    goto c;
b:
    SpriteAnim_ReleaseLayer(manager, animation, layerIndex);
    layerIndex++;
c:
    if (layerIndex < SPRITE_ANIMATION_LAYER_COUNT) goto b;
    MI_CpuFill8(animation, 0, SPRITE_ANIMATION_SIZE);
}
