#include "types.h"

extern void *List_Remove(void *listHead, void *node);
extern void SpriteAnim_ReleaseLayer(void *manager, void *animation, s32 layerIndex);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);

typedef struct {
    u8 pad[0x5fa4];
    void *activeAnimations;
} SpriteAnimReleaseManagerPrefixView;

typedef struct {
    u8 pad[8];
    s32 referenceCount;
} SpriteAnimationReferenceCountPrefixView;

void SpriteAnim_Release(SpriteAnimReleaseManagerPrefixView *manager, SpriteAnimationReferenceCountPrefixView *animation)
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
    if (layerIndex < 4) goto b;
    MI_CpuFill8(animation, 0, 0x154);
}
