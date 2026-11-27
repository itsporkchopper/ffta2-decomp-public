#include "types.h"
typedef struct { u8 pad[0x26ad]; u8 f : 1; } A;
void UnitActorManager_SetRecycledAnimationCachePreference(A *o, u32 v)
{
    o->f = (u8)v;
}
