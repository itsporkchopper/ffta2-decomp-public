#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
#include "unit_actor_afterimage.h"
extern void *List_Remove(void *a, void *node);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
#pragma opt_strength_reduction off
SpriteInstance *UnitActorAfterimage_AcquireInstance(UnitActorAfterimage *afterimages)
{
    SpriteInstance *leastOpaque = afterimages->snapshots;
    SpriteAnimation *animation = afterimages->actor->animationEntry->animation;
    s32 snapshotIndex = 0;
    goto c;
b:
    if (afterimages->snapshots[snapshotIndex].key == 0) {
        return &afterimages->snapshots[snapshotIndex];
    }
    if (afterimages->snapshots[snapshotIndex].alpha < leastOpaque->alpha) {
        leastOpaque = &afterimages->snapshots[snapshotIndex];
    }
    snapshotIndex++;
c:
    if (snapshotIndex < ((volatile UnitActorAfterimage *)afterimages)->capacity) goto b;
    animation->instances = List_Remove(animation->instances, leastOpaque);
    MI_CpuFill8(leastOpaque, 0, sizeof(*leastOpaque));
    return leastOpaque;
}
