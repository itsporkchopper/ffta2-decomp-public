#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"
#include "unit_actor_afterimage.h"
extern s32 _s32_div_f(s32 numerator, s32 denominator);
extern SpriteInstance *List_Remove(SpriteInstance *head, SpriteInstance *node);
extern SpriteInstance *List_Prepend(SpriteInstance *head, SpriteInstance *node);
extern s32 List_Count(SpriteInstance *node);
extern void *Graphics_AdvancePolygonId(void);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
void UnitActorAfterimage_Update(UnitActorAfterimage *afterimages)
{
    SpriteAnimation *animation;
    SpriteInstance *instance;
    SpriteInstance *nextInstance;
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
    if (instance == &afterimages->actor->instance) goto n0;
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
    if (i < ((volatile UnitActorAfterimage *)afterimages)->capacity) goto b1;
n0:
    instance = nextInstance;
c0:
    if (instance != 0) goto b0;
    instance = UnitActorAfterimage_AcquireInstance(afterimages);
    *instance = afterimages->actor->instance;
    instance->key = instance;
    instance->unk_08 = 0;
    instance->flags |= 0x1000000;
    instance->next = 0;
    instance->prev = 0;
    instance->color = afterimages->color;
    instance->depthOffset = -(List_Count(animation->instances) + 1);
    instance->positionCallback = afterimages->actor->instance.positionCallback;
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
    if (instance == &afterimages->actor->instance) goto n2;
    instance->polygonId = (u32)Graphics_AdvancePolygonId();
    instance->projectedZ = afterimages->actor->instance.projectedZ - 1;
    i = 0;
    goto c3;
b3:
    instance->pieceDepths[i] = afterimages->actor->instance.pieceDepths[i] - 6;
    i++;
c3:
    if ((u32)i < 4) goto b3;
n2:
    instance = nextInstance;
c2:
    if (instance != 0) goto b2;
}
