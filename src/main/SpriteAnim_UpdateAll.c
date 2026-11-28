#include "types.h"

extern void SpriteAnim_Update(void *manager, void *animation);
extern void *List_Remove(void *listHead, void *node);
extern void *List_Append(void *listHead, void *node);

typedef struct SpriteAnimUpdateListLink {
    struct SpriteAnimUpdateListLink *next;
} SpriteAnimUpdateListLink;

typedef struct {
    u8 pad[0x5fa4];
    SpriteAnimUpdateListLink *activeAnimations;
    u32 fa8;
} SpriteAnimUpdateListManagerPrefixView;

void SpriteAnim_UpdateAll(SpriteAnimUpdateListManagerPrefixView *manager)
{
    SpriteAnimUpdateListLink *animation;
    if (manager->fa8 & 1) return;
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
