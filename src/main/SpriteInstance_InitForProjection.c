#include "types.h"

extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void SpriteInstance_UpdateFlags(void *p, u32 a, u32 b);
extern void SpriteInstance_SetColor(void *p, u32 v);
extern void SpriteInstance_SetAlpha(void *p, u32 v);
extern void SpriteInstance_SetScale(void *p, u32 a, u32 b);

void SpriteInstance_InitForProjection(u8 *instance)
{
    MI_CpuFill8(instance, 0, 0x54);
    *(s16 *)(instance + 0x1a) = -1;
    *(s16 *)(instance + 0x1c) = -1;
    *(s16 *)(instance + 0x1e) = -1;
    SpriteInstance_UpdateFlags(instance, 0, 1);
    SpriteInstance_SetColor(instance, 0x7fff);
    SpriteInstance_SetAlpha(instance, 0x1f);
    SpriteInstance_SetScale(instance, 0x1000, 0x1000);
}
