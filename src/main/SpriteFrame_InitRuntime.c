#include "types.h"
typedef struct { s16 textureKind, frameCount; u32 textureAddress, paletteAddress; } D;
typedef struct { u8 pad[0xc]; s16 frameCount; s16 textureKind; } H;
extern u8 *SpriteFrame_GetLayoutData(H *);
extern u32 SpriteFrame_GetLayoutDataSize(H *);
extern void MI_CpuCopy8(u8 *, u8 *, u32);
void SpriteFrame_InitRuntime(D *frameSet, H *resource, u32 textureAddress, u32 paletteAddress)
{
    u8 *layoutData;
    frameSet->textureKind = resource->textureKind;
    frameSet->frameCount = resource->frameCount;
    frameSet->textureAddress = textureAddress;
    frameSet->paletteAddress = paletteAddress;
    layoutData = SpriteFrame_GetLayoutData(resource);
    MI_CpuCopy8(layoutData, (u8 *)frameSet + 0xc, SpriteFrame_GetLayoutDataSize(resource));
}
