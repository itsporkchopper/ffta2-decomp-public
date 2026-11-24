#include "types.h"
typedef struct { u8 pad[0x14a]; u16 animationId; } AnimationIdAccess;
typedef struct { u8 pad[0x10]; AnimationIdAccess *animation; } AnimationCacheEntryAccess;
typedef struct { u8 pad[0x74]; AnimationCacheEntryAccess *animationEntry; } ActorAnimationAccess;
u32 UnitActor_GetAnimationIdOrNone(ActorAnimationAccess *actor)
{
    AnimationCacheEntryAccess *animationEntry = actor->animationEntry;
    if (animationEntry == 0) return 0xff;
    return animationEntry->animation->animationId;
}
