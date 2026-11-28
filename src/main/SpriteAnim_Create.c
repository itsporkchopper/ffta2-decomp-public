#include "types.h"

extern u8 *SpriteAnim_FindFree(void *manager);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 SpriteResource_GetAnimationTableStride(void *animationTable);
extern BOOL SpriteResource_HasAnimationLayer(void *resourceCache, u32 resourceId, u32 animationId, s32 directionBank, s32 layerIndex);
extern void SpriteAnim_SetDirection(void *animation, s32 direction);
extern void SpriteResource_RequestAnimation(void *resourceCache, u32 resourceId, u32 animationId, u32 c3, u32 d);

typedef struct {
    u8 pad[0x3dd4];
    void *animationTable;
} SpriteAnimCreateResourceCacheAccess;

typedef struct {
    u8 pad[0x5fa0];
    SpriteAnimCreateResourceCacheAccess *resourceCache;
} SpriteAnimCreateManagerAccess;

typedef struct {
    u8 b[0x44];
} E4;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
u8 *SpriteAnim_Create(SpriteAnimCreateManagerAccess *manager, u32 resourceId, u32 animationId, u32 c, u32 d)
{
    u8 *animation;
    u32 i;
    u8 *directionBankView;
    u32 layerIndex;

    animation = SpriteAnim_FindFree(manager);
    MI_CpuFill8(animation, 0, 0x154);
    *(u32 *)(animation + 0x144) = 0x8001;
    *(u16 *)(animation + 0x148) = resourceId;
    *(u16 *)(animation + 0x14a) = animationId;
    *(u32 *)(animation + 0xc) = animationId | (resourceId << 16);
    *(u32 *)(animation + 8) = *(u32 *)(animation + 8) + 1;
    SpriteResource_GetAnimationTableStride(manager->resourceCache->animationTable);
    i = 0;
    goto co;
bo:
    layerIndex = 0;
    directionBankView = animation + i * 0x10;
    goto ci;
bi:
    if (SpriteResource_HasAnimationLayer(manager->resourceCache, resourceId, animationId, i, layerIndex)) {
        *(s32 *)(directionBankView + layerIndex * 4 + 0x10) = 0;
    } else {
        *(s32 *)(directionBankView + layerIndex * 4 + 0x10) = -1;
    }
    layerIndex++;
ci:
    if (layerIndex < 4) goto bi;
    i++;
co:
    if (i < 2) goto bo;
    i = 0;
    goto ko;
kb:
    {
        u8 *p = animation + i * 0x44;
        *(u16 *)(p + 0x58) = 0xffff;
        p[0x5a] = 0xff;
        p[0x5b] = 0;
        *(u16 *)(p + 0x5c) = 0xffff;
        p[0x60] = 0;
        p[0x61] = 0;
        *(u16 *)(p + 0x62) = 0;
        *(u16 *)(p + 0x64) = 0;
    }
    i++;
ko:
    if (i < 4) goto kb;
    SpriteAnim_SetDirection(animation, 0);
    SpriteResource_RequestAnimation(manager->resourceCache, resourceId, animationId, c, d);
    return animation;
}
