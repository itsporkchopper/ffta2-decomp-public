#include "types.h"

extern BOOL UnitActor_IsFogEnabled(void *o);
extern void SpriteAnim_SetFogEnabled(void *a, u32 b);

typedef struct {
    u8 pad[0x10];
    void *animation;
} AnimationCacheEntryAccess;

typedef struct {
    u8 pad[0x74];
    AnimationCacheEntryAccess *animationEntry;
    u8 pad2[0xda - 0x78];
    u16 actorFlags;
} ActorAnimationFlagsAccess;

BOOL UnitActor_SetFogEnabled(ActorAnimationFlagsAccess *actor, u32 enabled)
{
    BOOL old = UnitActor_IsFogEnabled(actor);
    if (enabled != 0) {
        actor->actorFlags |= 0x10;
    } else {
        actor->actorFlags &= ~0x10;
    }
    if (actor->animationEntry != 0) {
        SpriteAnim_SetFogEnabled(actor->animationEntry->animation, enabled);
    }
    return old;
}
