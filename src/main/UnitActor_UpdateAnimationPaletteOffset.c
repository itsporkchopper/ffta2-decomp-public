#include "types.h"

typedef struct { u8 pad[0x5b]; u8 paletteOffset; } SpritePaletteOffsetAccess;
typedef struct { u8 pad[0x10]; SpritePaletteOffsetAccess *animation; } AnimationCacheEntryAccess;
typedef struct { u8 pad[0xc]; u32 unit; u8 pad2[0xda - 0x10]; u16 actorFlags; } ActorPaletteOffsetAccess;

extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_GetDataProperty(u32, u32);
extern void UnitActor_BindPaletteOverrideThunk(ActorPaletteOffsetAccess *);

static inline BOOL bit(ActorPaletteOffsetAccess *actor) { return (Unit_GetProperty(actor->unit, 8) & 1) != 0; }

u32 UnitActor_UpdateAnimationPaletteOffset(ActorPaletteOffsetAccess *actor, AnimationCacheEntryAccess *entry)
{
    u8 paletteOffset;
    if (bit(actor)) {
        paletteOffset = Unit_GetDataProperty(actor->unit, 0x58);
        if (actor->actorFlags & 0x100) paletteOffset = 1;
    } else {
        paletteOffset = Unit_GetDataProperty(actor->unit, 0x57);
        if (actor->actorFlags & 0x100) paletteOffset = 0;
    }
    if (paletteOffset != entry->animation->paletteOffset) {
        entry->animation->paletteOffset = paletteOffset;
        UnitActor_BindPaletteOverrideThunk(actor);
    }
    return paletteOffset;
}
