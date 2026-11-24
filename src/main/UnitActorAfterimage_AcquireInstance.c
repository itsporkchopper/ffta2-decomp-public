#include "types.h"
typedef struct {
    u8 p0[0xc];
    u32 key;
    u8 p10[0x2e];
    u8 alpha;
    u8 p3f[0x15];
} E;
typedef struct { u8 p[0x150]; void *instances; } Q;
typedef struct { u8 p[0x10]; Q *animation; } R;
typedef struct { u8 p[0x74]; R *animationEntry; } S;
typedef struct {
    u8 p0[0x10];
    S *actor;
    s16 capacity;
    u8 p16[6];
    E snapshots[1];
} O;
extern void *List_Remove(void *a, void *b);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
#pragma opt_strength_reduction off
E *UnitActorAfterimage_AcquireInstance(O *afterimages)
{
    E *leastOpaque = afterimages->snapshots;
    Q *animation = afterimages->actor->animationEntry->animation;
    s32 i = 0;
    goto c;
b:
    if (afterimages->snapshots[i].key == 0) {
        return &afterimages->snapshots[i];
    }
    if (afterimages->snapshots[i].alpha < leastOpaque->alpha) {
        leastOpaque = &afterimages->snapshots[i];
    }
    i++;
c:
    if (i < ((volatile O *)afterimages)->capacity) goto b;
    animation->instances = List_Remove(animation->instances, leastOpaque);
    MI_CpuFill8(leastOpaque, 0, 0x54);
    return leastOpaque;
}
