#include "types.h"

extern void MI_CpuFill8(void *p, s32 v, s32 n);

typedef struct {
    u8 p0[0x10]; u32 flags; u8 p1[0x0c]; s16 projectedX, projectedY, projectedZ; u8 p2[0x0a];
    s32 scaleX, scaleY; u8 p3[6]; u8 alpha; u8 p4; u8 p5[4]; u16 color;
} S;

void SpriteInstance_Init(S *instance)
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
