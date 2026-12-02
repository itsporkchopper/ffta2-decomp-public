#include "types.h"
#include "sprite_instance.h"

extern void MI_CpuFill8(void *p, s32 v, s32 n);

void SpriteInstance_Init(SpriteInstance *instance)
{
    MI_CpuFill8(instance, 0, 0x54);
    instance->flags |= 1;
    instance->scaleX = 0x1000;
    instance->scaleY = 0x1000;
    instance->alpha = 0x1f;
    instance->color = 0x7fff;
    instance->projectedX = -0x1000;
    instance->projectedY = -0x1000;
    instance->projectedZ = -0x1000;
}
