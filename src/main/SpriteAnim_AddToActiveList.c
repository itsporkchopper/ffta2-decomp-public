#include "sprite_resource.h"

typedef struct N ListNode;
extern ListNode *List_Prepend(ListNode *listHead, ListNode *node);

void SpriteAnim_AddToActiveList(SpriteAnimManager *manager, SpriteAnimation *animation)
{
    manager->activeAnimations = List_Prepend(manager->activeAnimations, (ListNode *)animation);
}
