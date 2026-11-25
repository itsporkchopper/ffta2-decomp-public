#include "types.h"

typedef struct {
    u8 pad[0xda];
    u16 actorFlags;
} ActorFlagsAccess;

BOOL UnitActor_IsFogEnabled(ActorFlagsAccess *actor)
{
    return (actor->actorFlags & 0x10) != 0;
}
