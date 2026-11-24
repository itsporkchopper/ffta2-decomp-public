#include "types.h"
typedef struct { u8 pad[0x150]; void *instances; } In;
typedef struct { u8 pad[0x10]; In *animation; } Q;
typedef struct { u8 pad[0x74]; Q *animationEntry; } P;
typedef struct { u8 pad[0xc]; u32 key; u8 pad2[0x54 - 0x10]; } El;
typedef struct { u8 pad[0x10]; P *actor; s16 capacity; u8 pad2[6]; El snapshots[1]; } S;
extern s32 List_FindByKey(void *, void *);
extern void *List_Remove(void *, void *);
extern void Mem_Free(void *);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void UnitActorAfterimage_Destroy(S *afterimages)
{
    u32 snapshotOffset;
    s32 i = 0;
    In *animation = afterimages->actor->animationEntry->animation;
    goto cond;
body:
    snapshotOffset = i * 0x54;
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
