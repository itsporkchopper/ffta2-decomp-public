#include "sprite_resource.h"

extern void SpriteAnim_QueueTextureUploads(SpriteAnimation *animation);

u32 SpriteAnim_QueueAllTextureUploads(SpriteAnimManager *manager)
{
    SpriteAnimation *animation = manager->activeAnimations;
    goto c;
b:
    SpriteAnim_QueueTextureUploads(animation);
    animation = animation->next;
c:
    if (animation != 0) goto b;
    return 1;
}
