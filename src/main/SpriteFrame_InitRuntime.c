#include "types.h"
typedef struct { s16 textureKind, frameCount; u32 textureAddress, paletteAddress; } SpriteFrameSet;
typedef struct { u8 pad[0xc]; s16 frameCount; s16 textureKind; } SpriteFrameResource;
extern u8 *SpriteFrame_GetLayoutData(SpriteFrameResource *);
extern u32 SpriteFrame_GetLayoutDataSize(SpriteFrameResource *);
extern void MI_CpuCopy8(u8 *, u8 *, u32);
void SpriteFrame_InitRuntime(SpriteFrameSet *frameSet, SpriteFrameResource *resource, u32 textureAddress, u32 paletteAddress)
{
    u8 *layoutData;
    frameSet->textureKind = resource->textureKind;
    frameSet->frameCount = resource->frameCount;
    frameSet->textureAddress = textureAddress;
    frameSet->paletteAddress = paletteAddress;
    layoutData = SpriteFrame_GetLayoutData(resource);
    MI_CpuCopy8(layoutData, (u8 *)frameSet + 0xc, SpriteFrame_GetLayoutDataSize(resource));
}
