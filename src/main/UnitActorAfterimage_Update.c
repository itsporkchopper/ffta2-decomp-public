#include "types.h"
typedef struct E {
    struct E *next;
    u32 prev;
    u32 f8;
    struct E *key;
    u32 flags;
    u8 p14[0x10];
    s16 h24;
    s16 h26[4];
    u8 p2e[0x10];
    u8 alpha;
    u8 p3f;
    s16 depthOffset;
    u8 p42[2];
    u16 color;
    u8 p46[2];
    void *f48;
    void *f4c;
    u8 p50[4];
} E;
typedef struct { u8 p[0x150]; E *instances; } Q;
typedef struct { u8 p[0x10]; Q *animation; } Y;
typedef struct {
    u8 p0[0x1c];
    E e0;
    u8 p70[0x8];
} XD;
typedef struct {
    u8 p0[0x1c];
    u8 p1c[0x24];
    s16 h40;
    s16 h42[4];
    u8 p4a[0x1e];
    void *f68;
    u8 p6c[8];
    Y *animationEntry;
} X;
typedef struct {
    u8 p0[0x10];
    X *actor;
    s16 capacity;
    u8 p16[2];
    u16 color;
    u8 p1a[2];
    E snapshots[1];
} O;
extern s32 _s32_div_f(s32 a, s32 b);
extern E *List_Remove(E *list, E *e);
extern E *List_Prepend(E *list, E *e);
extern s32 List_Count(E *list);
extern E *UnitActorAfterimage_AcquireInstance(O *o);
extern void *Graphics_AdvancePolygonId(void);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void UnitActorAfterimage_Update(O *afterimages)
{
    Q *animation;
    E *instance;
    E *nextInstance;
    s32 alphaDecay;
    s32 i;
    s32 alpha;

    alphaDecay = _s32_div_f(0x1f, afterimages->capacity);
    if (alphaDecay == 0) {
        alphaDecay = 1;
    }
    animation = afterimages->actor->animationEntry->animation;
    instance = animation->instances;
    goto c0;
b0:
    nextInstance = instance->next;
    if (instance == (E *)((u8 *)afterimages->actor + 0x1c)) goto n0;
    i = 0;
    goto c1;
b1:
    if (instance == &afterimages->snapshots[i]) {
        alpha = instance->alpha - alphaDecay;
        if (alpha < 0) {
            alpha = 0;
        }
        instance->alpha = alpha;
        if (instance->alpha == 0) {
            instance->key = 0;
            animation->instances = List_Remove(animation->instances, instance);
        }
        goto n0;
    }
    i++;
c1:
    if (i < ((volatile O *)afterimages)->capacity) goto b1;
n0:
    instance = nextInstance;
c0:
    if (instance != 0) goto b0;
    instance = UnitActorAfterimage_AcquireInstance(afterimages);
    *instance = *(E *)((u8 *)afterimages->actor + 0x1c);
    instance->key = instance;
    instance->f8 = 0;
    instance->flags |= 0x1000000;
    instance->next = 0;
    instance->prev = 0;
    instance->color = afterimages->color;
    instance->depthOffset = -(List_Count(animation->instances) + 1);
    instance->f4c = afterimages->actor->f68;
    alpha = instance->alpha - alphaDecay;
    if (alpha < 0) {
        alpha = 0;
    }
    instance->alpha = alpha;
    animation->instances = List_Prepend(animation->instances, instance);
    instance = animation->instances;
    goto c2;
b2:
    nextInstance = instance->next;
    if (instance == (E *)((u8 *)afterimages->actor + 0x1c)) goto n2;
    instance->f48 = Graphics_AdvancePolygonId();
    instance->h24 = afterimages->actor->h40 - 1;
    i = 0;
    goto c3;
b3:
    instance->h26[i] = afterimages->actor->h42[i] - 6;
    i++;
c3:
    if ((u32)i < 4) goto b3;
n2:
    instance = nextInstance;
c2:
    if (instance != 0) goto b2;
}
