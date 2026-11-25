#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct { u8 pad[0x10]; I *p10; } N;
typedef struct ActorAccess { u8 pad[0x74]; N *f74; } ActorAccess;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a8]; ActorAccess *projectionActor; u8 pad3[4]; N **f5b0; } ActorProjectionManagerAccess;

extern void UnitActorManager_SetGroupAnimationFrame(ActorProjectionManagerAccess *, u32);
extern void UnitActor_SetAnimationFrame(ActorAccess *, u32);

void UnitActorManager_SetAnimationFrame(ActorProjectionManagerAccess *manager, ActorAccess *actor, u32 frame)
{
    if (manager->projectionActor == actor) {
        UnitActorManager_SetGroupAnimationFrame(manager, frame);
    } else {
        UnitActor_SetAnimationFrame(actor, (u16)frame);
    }
}
