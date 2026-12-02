#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern BOOL UnitActor_ArePaletteUpdatesEnabled(void *actor);
extern void SpriteAnim_SetPaletteUpdatesEnabled(SpriteAnimation *animation, u32 enabled);

BOOL UnitActor_SetPaletteUpdatesEnabled(UnitActor *actor, u32 enabled)
{
    BOOL wasEnabled = UnitActor_ArePaletteUpdatesEnabled(actor);
    if (enabled != 0) {
        actor->flags &= ~8;
    } else {
        actor->flags |= 8;
    }
    if (actor->animationEntry != 0) {
        SpriteAnim_SetPaletteUpdatesEnabled(actor->animationEntry->animation, enabled);
    }
    return wasEnabled;
}
