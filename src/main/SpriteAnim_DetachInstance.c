#include "sprite_resource.h"
typedef struct N ListNode;
extern ListNode *List_Remove(ListNode *listHead, ListNode *node);

void SpriteAnim_DetachInstance(SpriteAnimation *animation, struct SpriteInstance *instance)
{
    animation->instances = (struct SpriteInstance *)List_Remove(
        (ListNode *)animation->instances, (ListNode *)instance);
}
