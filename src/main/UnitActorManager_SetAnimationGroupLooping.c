#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
extern void UnitActor_SetAnimationLooping(UnitActor *actor, s32 looping);

void UnitActorManager_SetAnimationGroupLooping(UnitActorManager *manager, s32 looping)
{
    UnitActor *groupActor;
    s32 linkedAnimationEntryIndex;
    groupActor = manager->projectionActor;
    if (groupActor == 0) return;
    UnitActor_SetAnimationLooping(groupActor, looping);
    linkedAnimationEntryIndex = 0;
    goto cond;
body:
    {
        UnitActorAnimationCacheEntry *animationEntry = manager->projectionAnimationEntries[linkedAnimationEntryIndex];
        if (animationEntry != 0) {
            SpriteAnimation *animation = animationEntry->animation;
            if (looping != 0) {
                ((volatile SpriteAnimation *)animation)->flags |= SPRITE_ANIMATION_FLAG_LOOPING;
                goto next;
            }
            ((volatile SpriteAnimation *)animation)->flags &= ~SPRITE_ANIMATION_FLAG_LOOPING;
        }
    }
next:
    linkedAnimationEntryIndex++;
cond:
    if (linkedAnimationEntryIndex < 5) goto body;
}
