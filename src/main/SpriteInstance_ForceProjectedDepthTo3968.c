#include "types.h"
#include "sprite_instance.h"
s32 SpriteInstance_ForceProjectedDepthTo3968(SpriteInstance *instance)
{
    instance->projectedZBits = 0xf80;
    return 1;
}
