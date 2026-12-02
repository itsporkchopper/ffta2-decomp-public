#include "sprite_resource.h"
typedef struct N ListNode;
extern ListNode *List_Append(ListNode *listHead, ListNode *node);

void SpriteAnim_AttachInstance(SpriteAnimation *animation, struct SpriteInstance *instance)
{
    animation->instances = (struct SpriteInstance *)List_Append(
        (ListNode *)animation->instances, (ListNode *)instance);
}
