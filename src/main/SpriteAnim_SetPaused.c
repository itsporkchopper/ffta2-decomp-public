#include "types.h"

typedef struct { u8 pad[0x144]; u32 flags; } SpriteAnimPauseAnimationPrefixView;

void SpriteAnim_SetPaused(SpriteAnimPauseAnimationPrefixView *animation, s32 paused)
{
    animation->flags = animation->flags & ~0x200;
    if (paused != 0) {
        animation->flags = animation->flags | 0x200;
    }
}
