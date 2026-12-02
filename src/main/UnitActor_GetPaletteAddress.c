#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern s32 SpriteAnim_GetPaletteAddress(SpriteAnimation *animation);

s32 UnitActor_GetPaletteAddress(UnitActor *actor)
{
    if (actor->animationEntry == 0) return -1;
    return SpriteAnim_GetPaletteAddress(actor->animationEntry->animation);
}
