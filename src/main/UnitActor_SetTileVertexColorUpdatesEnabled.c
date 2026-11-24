#include "types.h"
extern void UnitActor_UpdateInstanceTileVertexColorMode(void);
typedef struct { u8 p[0x2c]; u32 instanceFlags; u8 q[6]; s16 previousWorldX; s16 previousWorldY; s16 previousWorldZ; u8 r[0x2c]; void *positionCallback; void *callbackData; } ActorInstanceCallbackAccess;
void UnitActor_SetTileVertexColorUpdatesEnabled(ActorInstanceCallbackAccess *actor, s32 enabled)
{
    if (enabled != 0) {
        actor->positionCallback = (void *)UnitActor_UpdateInstanceTileVertexColorMode;
        actor->callbackData = actor;
    } else {
        actor->positionCallback = 0;
        actor->instanceFlags &= ~0x2000000;
    }
    actor->previousWorldX = -1;
    actor->previousWorldY = -1;
    actor->previousWorldZ = -1;
}
