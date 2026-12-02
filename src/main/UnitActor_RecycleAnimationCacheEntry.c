#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern BOOL SpriteAnim_AreResourcesReady(SpriteAnimation *);
extern UnitActorAnimationCacheEntry *List_Remove(UnitActorAnimationCacheEntry *, UnitActorAnimationCacheEntry *);
extern void SpriteAnim_Release(u32, SpriteAnimation *);

UnitActorAnimationCacheEntry *UnitActor_RecycleAnimationCacheEntry(UnitActorManager *actorManager, UnitActor *actor)
{
    UnitActorAnimationCacheEntry *listHead = actor->animationCacheList1;
    UnitActorAnimationCacheEntry *entry = 0;
    UnitActorAnimationCacheEntry *nextEntry;
    if (listHead != 0) {
        if (listHead->next == 0 && actor->animationEntry == listHead) {
        } else {
            entry = listHead;
            goto cf7c;
        bf7c:
            entry = nextEntry;
        cf7c:
            nextEntry = entry->next;
            if (nextEntry != 0) goto bf7c;
            goto tf7c;
        lf7c:
            if (entry != actor->animationEntry && SpriteAnim_AreResourcesReady(entry->animation)) {
                actor->animationCacheList1 = List_Remove(actor->animationCacheList1, entry);
                goto df7c;
            }
            entry = entry->prev;
        tf7c:
            if (entry != 0) goto lf7c;
        df7c:;
        }
    }
    if (entry == 0) {
        listHead = actor->animationCacheList0;
        if (listHead == 0) return 0;
        if (listHead->next != 0) {
            entry = listHead;
            goto cf78;
        bf78:
            entry = nextEntry;
        cf78:
            nextEntry = entry->next;
            if (nextEntry != 0) goto bf78;
            goto tf78;
        lf78:
            if (entry != actor->animationEntry && SpriteAnim_AreResourcesReady(entry->animation)) {
                actor->animationCacheList0 = List_Remove(actor->animationCacheList0, entry);
                goto df78;
            }
            entry = entry->prev;
        tf78:
            if (entry != 0) goto lf78;
        df78:;
        }
    }
    if (entry == 0) return 0;
    SpriteAnim_Release(actorManager->spriteAnimManager, entry->animation);
    entry->animation = 0;
    entry->cacheKey = 0;
    return entry;
}
