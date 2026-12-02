#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern void SpriteAnim_InvalidatePaletteUploads(SpriteAnimation *animation);

u32 UnitActor_BindPaletteOverride(UnitActor *actor)
{
    if (actor->animationEntry == 0) return 0;
    actor->animationEntry->animation->paletteOverride = actor->paletteBuffer;
    actor->flags |= 0x2000;
    SpriteAnim_InvalidatePaletteUploads(actor->animationEntry->animation);
    return 1;
}
