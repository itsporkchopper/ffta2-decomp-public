#include "types.h"
#include "sprite_instance.h"

extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void SpriteInstance_UpdateFlags(void *instance, u32 clearMask, u32 setBits);
extern void SpriteInstance_SetColor(void *instance, u32 color);
extern void SpriteInstance_SetAlpha(void *instance, u32 alpha);
extern void SpriteInstance_SetScale(void *instance, u32 scaleX, u32 scaleY);

void SpriteInstance_InitForProjection(SpriteInstance *instance)
{
    MI_CpuFill8(instance, 0, 0x54);
    instance->previousWorldPosition.x = -1;
    instance->previousWorldPosition.y = -1;
    instance->previousWorldPosition.z = -1;
    SpriteInstance_UpdateFlags(instance, 0, 1);
    SpriteInstance_SetColor(instance, 0x7fff);
    SpriteInstance_SetAlpha(instance, 0x1f);
    SpriteInstance_SetScale(instance, 0x1000, 0x1000);
}
