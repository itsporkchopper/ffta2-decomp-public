#include "types.h"
#include "sprite_resource.h"
#include "unit.h"
#include "unit_actor.h"

extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_GetDataProperty(u32, u32);
extern void UnitActor_BindPaletteOverrideThunk(UnitActor *);

static inline BOOL bit(UnitActor *actor) { return (Unit_GetProperty(actor->unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }

u32 UnitActor_UpdateAnimationPaletteOffset(UnitActor *actor, UnitActorAnimationCacheEntry *entry)
{
    u8 paletteOffset;
    if (bit(actor)) {
        paletteOffset = Unit_GetDataProperty(actor->unit, 0x58);
        if (actor->flags & 0x100) paletteOffset = 1;
    } else {
        paletteOffset = Unit_GetDataProperty(actor->unit, 0x57);
        if (actor->flags & 0x100) paletteOffset = 0;
    }
    if (paletteOffset != entry->animation->layers[0].paletteIndexOffset) {
        entry->animation->layers[0].paletteIndexOffset = paletteOffset;
        UnitActor_BindPaletteOverrideThunk(actor);
    }
    return paletteOffset;
}
