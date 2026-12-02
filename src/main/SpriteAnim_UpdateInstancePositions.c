#include "sprite_resource.h"
#include "sprite_instance.h"

extern void SpriteInstance_UpdateProjectedPosition(SpriteAnimation *animation, void *instance, s32 c);

void SpriteAnim_UpdateInstancePositions(SpriteAnimation *animation, s32 positionUpdateArgument)
{
    SpriteInstance *instance = animation->instances;
    goto cond;
body:
    SpriteInstance_UpdateProjectedPosition(animation, instance, positionUpdateArgument);
    instance = instance->next;
cond:
    if (instance != 0) goto body;
}
