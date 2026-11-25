#include "types.h"

extern void WorldMap_ReleaseNodeStateEffect(u32 i);

void WorldMap_ReleaseNodeStateEffects(void)
{
    s32 i = 0;
    goto test;
body:
    WorldMap_ReleaseNodeStateEffect(i);
    i++;
test:
    if (i < 16) goto body;
}
