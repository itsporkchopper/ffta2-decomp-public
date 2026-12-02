#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern BOOL UnitActor_IsFogEnabled(void *actor);
extern void SpriteAnim_SetFogEnabled(SpriteAnimation *animation, u32 enabled);

BOOL UnitActor_SetFogEnabled(UnitActor *actor, u32 enabled)
{
    BOOL wasFogEnabled = UnitActor_IsFogEnabled(actor);
    if (enabled != 0) {
        actor->flags |= 0x10;
    } else {
        actor->flags &= ~0x10;
    }
    if (actor->animationEntry != 0) {
        SpriteAnim_SetFogEnabled(actor->animationEntry->animation, enabled);
    }
    return wasFogEnabled;
}
