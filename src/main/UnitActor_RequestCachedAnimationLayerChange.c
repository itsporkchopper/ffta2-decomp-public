#include "types.h"

extern u32 UnitActor_ResolveAnimationResource(void *o, u32 a, u32 b);
extern void *List_FindByKey(void *a, u32 k);
extern u32 SpriteAnim_RequestLayerResourceChange(void *a, void *b, u32 c, u32 d, u32 e, u32 f, u32 g);

typedef struct {
    u8 pad[0x144];
    u32 animationFlags;
} SpriteAnimationFlagsAccess;

typedef struct {
    u8 pad[0x10];
    SpriteAnimationFlagsAccess *animation;
} AnimationCacheEntryAccess;

typedef struct {
    u8 pad[0x78];
    void *f78;
    void *f7c;
    u8 pad2[0xda - 0x80];
    u16 actorFlags;
} ActorAnimationCacheAccess;

u32 UnitActor_RequestCachedAnimationLayerChange(u8 *self, ActorAnimationCacheAccess *actor, u32 layerIndex, u32 cachedAnimationId, u16 replacementResourceId, u16 replacementAnimationId, u32 a7, u32 a8, u32 a9)
{
    u32 key;
    AnimationCacheEntryAccess *entry;
    u32 resourceId = UnitActor_ResolveAnimationResource(actor, cachedAnimationId, (actor->actorFlags & 4) != 0);
    key = cachedAnimationId | (resourceId << 16);
    entry = List_FindByKey(actor->f78, key);
    if (entry == 0) {
        entry = List_FindByKey(actor->f7c, key);
    }
    if (entry == 0) return 0;
    if (a9 != 0) {
        entry->animation->animationFlags |= 0x20000000;
    } else {
        entry->animation->animationFlags &= ~0x20000000;
    }
    return SpriteAnim_RequestLayerResourceChange(*(void **)(self + 0x25a4), entry->animation, layerIndex, replacementResourceId, replacementAnimationId, a7 == 0, a8);
}
