#include "sprite_resource.h"

extern void SpriteAnim_Update(SpriteAnimManager *manager, SpriteAnimation *animation);
extern void *List_Remove(void *listHead, void *node);
extern void *List_Append(void *listHead, void *node);

void SpriteAnim_UpdateAll(SpriteAnimManager *manager)
{
    SpriteAnimation *animation;
    if (manager->managerFlags & 1) return;
    animation = manager->activeAnimations;
    goto c;
b:
    SpriteAnim_Update(manager, animation);
    animation = animation->next;
c:
    if (animation != 0) goto b;
    animation = manager->activeAnimations;
    if (animation == 0) return;
    manager->activeAnimations = List_Remove(animation, animation);
    manager->activeAnimations = List_Append(manager->activeAnimations, animation);
}
