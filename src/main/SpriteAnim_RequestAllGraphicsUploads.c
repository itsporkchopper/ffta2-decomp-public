#include "sprite_resource.h"

extern void SpriteAnim_QueueAllTextureUploads(SpriteAnimManager *manager);
extern void SpriteAnim_InvalidatePaletteUploads(SpriteAnimation *animation);

void SpriteAnim_RequestAllGraphicsUploads(SpriteAnimManager *manager)
{
    SpriteAnimation *animation;
    SpriteAnim_QueueAllTextureUploads(manager);
    animation = manager->activeAnimations;
    goto c;
b:
    SpriteAnim_InvalidatePaletteUploads(animation);
    animation = animation->next;
c:
    if (animation != 0) goto b;
}
