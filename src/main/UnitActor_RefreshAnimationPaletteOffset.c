#include "types.h"

typedef struct { u8 pad[0x5b]; u8 paletteOffset; } SpritePaletteOffsetAccess;
typedef struct { u8 pad[0x10]; SpritePaletteOffsetAccess *animation; } AnimationCacheEntryAccess;
typedef struct { u8 pad[0x74]; AnimationCacheEntryAccess *animationEntry; } ActorAnimationEntryAccess;

extern u32 UnitActor_UpdateAnimationPaletteOffset(ActorAnimationEntryAccess *, AnimationCacheEntryAccess *);
extern void UnitActor_BindPaletteOverrideThunk(ActorAnimationEntryAccess *);

void UnitActor_RefreshAnimationPaletteOffset(ActorAnimationEntryAccess *actor)
{
    AnimationCacheEntryAccess *entry = actor->animationEntry;
    u8 old;
    u32 newOffset;
    if (entry == 0) return;
    old = entry->animation->paletteOffset;
    newOffset = UnitActor_UpdateAnimationPaletteOffset(actor, entry);
    if (newOffset != old) {
        UnitActor_BindPaletteOverrideThunk(actor);
    }
}
