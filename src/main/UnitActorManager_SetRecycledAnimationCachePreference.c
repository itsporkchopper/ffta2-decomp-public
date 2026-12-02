#include "types.h"
typedef struct { u8 pad[0x26ad]; u8 recycledAnimationCachePreference : 1; } A;
void UnitActorManager_SetRecycledAnimationCachePreference(A *actorManager, u32 recycledAnimationCachePreference)
{
    actorManager->recycledAnimationCachePreference = (u8)recycledAnimationCachePreference;
}
