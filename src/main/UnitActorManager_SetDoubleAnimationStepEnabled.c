#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct { u8 pad[0x10]; I *p10; } N;
typedef struct ActorAccess { u8 pad[0x74]; N *f74; } ActorAccess;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a8]; ActorAccess *projectionActor; u8 pad3[4]; N **f5b0; } ActorProjectionManagerAccess;

extern void UnitActorManager_SetProjectionDoubleStepEnabled(ActorProjectionManagerAccess *, ActorAccess *, u32);
extern void UnitActor_SetDoubleAnimationStepEnabled(ActorAccess *, u32);

void UnitActorManager_SetDoubleAnimationStepEnabled(ActorProjectionManagerAccess *manager, ActorAccess *actor, u32 enabled)
{
    if (manager->projectionActor == actor) {
        UnitActorManager_SetProjectionDoubleStepEnabled(manager, actor, enabled);
    } else {
        UnitActor_SetDoubleAnimationStepEnabled(actor, enabled);
    }
}
