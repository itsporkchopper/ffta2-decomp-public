#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
#include "unit_actor_afterimage.h"
extern s32 List_FindByKey(void *, void *);
extern void *List_Remove(void *, void *);
extern void Mem_Free(void *);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void UnitActorAfterimage_Destroy(UnitActorAfterimage *afterimages)
{
    u32 snapshotOffset;
    s32 i = 0;
    SpriteAnimation *animation = afterimages->actor->animationEntry->animation;
    goto cond;
body:
    snapshotOffset = i * sizeof(SpriteInstance);
    if (List_FindByKey(animation->instances, (u8 *)afterimages->snapshots + snapshotOffset) != 0) {
        afterimages->snapshots[i].key = 0;
        animation->instances = List_Remove(animation->instances, (u8 *)afterimages->snapshots + snapshotOffset);
    }
    i++;
cond:
    if (i < afterimages->capacity) goto body;
    Mem_Free(afterimages);
}
#pragma opt_strength_reduction reset
