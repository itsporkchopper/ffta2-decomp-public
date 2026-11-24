#include "types.h"
typedef struct { u8 pad[0x3dd8]; u32 allocPrimaryBuffer; } B;
typedef struct {
    u8 pad[0x5fa0];
    B *resourceCache; u8 pad1[8]; s32 texturePool; s32 palettePool; u8 pad2[4];
    void *allocTexture; void *allocPalette; void *freeTexture; void *freePalette;
} C;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 RangePool_Create(s32 a, s32 b, s32 c, u32 d);
extern void func_0203da34(void);
extern void func_0203da58(void);
extern void func_020a24f8(void);
extern void func_020a2738(void);
void SpriteAnim_InitManager(C *manager, B *cache)
{
    MI_CpuFill8(manager, 0, 0x5fcc);
    manager->resourceCache = cache;
    manager->texturePool = RangePool_Create(0, 0x1000, 8, cache->allocPrimaryBuffer);
    manager->palettePool = RangePool_Create(0, 0x1000, 8, cache->allocPrimaryBuffer);
    manager->allocTexture = (void *)func_0203da34;
    manager->allocPalette = (void *)func_0203da58;
    manager->freeTexture = (void *)func_020a24f8;
    manager->freePalette = (void *)func_020a2738;
}
