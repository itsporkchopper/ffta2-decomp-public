#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern u32 UnitActor_UpdateAnimationPaletteOffset(UnitActor *, UnitActorAnimationCacheEntry *);
extern void UnitActor_BindPaletteOverrideThunk(UnitActor *);

void UnitActor_RefreshAnimationPaletteOffset(UnitActor *actor)
{
    UnitActorAnimationCacheEntry *animationEntry = actor->animationEntry;
    u8 oldPaletteOffset;
    u32 newOffset;
    if (animationEntry == 0) return;
    oldPaletteOffset = animationEntry->animation->layers[0].paletteIndexOffset;
    newOffset = UnitActor_UpdateAnimationPaletteOffset(actor, animationEntry);
    if (newOffset != oldPaletteOffset) {
        UnitActor_BindPaletteOverrideThunk(actor);
    }
}
