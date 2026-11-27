#include "types.h"
typedef struct AfterimageSpriteInstanceView {
    struct AfterimageSpriteInstanceView *next;
    u32 prev;
    u32 f8;
    struct AfterimageSpriteInstanceView *key;
    u32 flags;
    u8 p14[0x10];
    s16 projectedDepth;
    s16 pieceDepths[4];
    u8 p2e[0x10];
    u8 alpha;
    u8 p3f;
    s16 depthOffset;
    u8 p42[2];
    u16 color;
    u8 p46[2];
    void *polygonId;
    void *positionCallback;
    u8 p50[4];
} AfterimageSpriteInstanceView;
typedef struct { u8 p[0x150]; AfterimageSpriteInstanceView *instances; } AfterimageSpriteAnimationInstanceListView;
typedef struct { u8 p[0x10]; AfterimageSpriteAnimationInstanceListView *animation; } AfterimageActorAnimationCacheEntryView;
typedef struct {
    u8 p0[0x1c];
    AfterimageSpriteInstanceView e0;
    u8 p70[0x8];
} XD;
typedef struct {
    u8 p0[0x1c];
    u8 p1c[0x24];
    s16 projectedDepth;
    s16 pieceDepths[4];
    u8 p4a[0x1e];
    void *positionCallback;
    u8 p6c[8];
    AfterimageActorAnimationCacheEntryView *animationEntry;
} AfterimageSourceUnitActorPrefixView;
typedef struct {
    u8 p0[0x10];
    AfterimageSourceUnitActorPrefixView *actor;
    s16 capacity;
    u8 p16[2];
    u16 color;
    u8 p1a[2];
    AfterimageSpriteInstanceView snapshots[1];
} UnitActorAfterimageSnapshotArrayView;
extern s32 _s32_div_f(s32 numerator, s32 denominator);
extern AfterimageSpriteInstanceView *List_Remove(AfterimageSpriteInstanceView *head, AfterimageSpriteInstanceView *node);
extern AfterimageSpriteInstanceView *List_Prepend(AfterimageSpriteInstanceView *head, AfterimageSpriteInstanceView *node);
extern s32 List_Count(AfterimageSpriteInstanceView *head);
extern AfterimageSpriteInstanceView *UnitActorAfterimage_AcquireInstance(UnitActorAfterimageSnapshotArrayView *afterimages);
extern void *Graphics_AdvancePolygonId(void);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void UnitActorAfterimage_Update(UnitActorAfterimageSnapshotArrayView *afterimages)
{
    AfterimageSpriteAnimationInstanceListView *animation;
    AfterimageSpriteInstanceView *instance;
    AfterimageSpriteInstanceView *nextInstance;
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
    if (instance == (AfterimageSpriteInstanceView *)((u8 *)afterimages->actor + 0x1c)) goto n0;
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
    if (i < ((volatile UnitActorAfterimageSnapshotArrayView *)afterimages)->capacity) goto b1;
n0:
    instance = nextInstance;
c0:
    if (instance != 0) goto b0;
    instance = UnitActorAfterimage_AcquireInstance(afterimages);
    *instance = *(AfterimageSpriteInstanceView *)((u8 *)afterimages->actor + 0x1c);
    instance->key = instance;
    instance->f8 = 0;
    instance->flags |= 0x1000000;
    instance->next = 0;
    instance->prev = 0;
    instance->color = afterimages->color;
    instance->depthOffset = -(List_Count(animation->instances) + 1);
    instance->positionCallback = afterimages->actor->positionCallback;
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
    if (instance == (AfterimageSpriteInstanceView *)((u8 *)afterimages->actor + 0x1c)) goto n2;
    instance->polygonId = Graphics_AdvancePolygonId();
    instance->projectedDepth = afterimages->actor->projectedDepth - 1;
    i = 0;
    goto c3;
b3:
    instance->pieceDepths[i] = afterimages->actor->pieceDepths[i] - 6;
    i++;
c3:
    if ((u32)i < 4) goto b3;
n2:
    instance = nextInstance;
c2:
    if (instance != 0) goto b2;
}
