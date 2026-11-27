#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
extern s32 EfxElement_InitializeCommonState();
extern void EfxElement_UpdatePositionHistoryAndChannels(void *);
extern s32 Rand_NextBelow(u32);
typedef struct {
    u8 p0[0x10];
    u8 *resourceParameters;
    u8 p14[0x218 - 0x14];
    struct { s32 textureUOffset, textureVOffset; } componentTextureOffsets[2];
    u8 p228[0x228 - 0x228];
    s16 positionHistoryX[0x80];
    s16 positionHistoryY[0x80];
    s16 ribbonPointX[0x20];
    s16 ribbonPointY[0x20];
} EfxRibbonInitializationAccessView;
typedef struct { u8 p[0xac]; u32 textureUOffsetRandomBound; u32 textureVOffsetRandomBound; } EfxRibbonComponentRandomOffsetPrefixView;
u32 EfxElement_InitializeRibbonSegments(EfxRibbonInitializationAccessView *element)
{
    u8 *resourceParameters;
    s32 i;
    if (EfxElement_InitializeCommonState() == 0) return 0;
    resourceParameters = element->resourceParameters;
    EfxElement_UpdatePositionHistoryAndChannels(element);
    i = 1;
    goto c1;
b1: element->positionHistoryX[i] = element->positionHistoryX[0];
    element->positionHistoryY[i] = element->positionHistoryY[0];
    i++;
c1: if (i < 0x80) goto b1;
    i = 1;
    goto c2;
b2: element->ribbonPointX[i] = element->ribbonPointX[0];
    element->ribbonPointY[i] = element->ribbonPointY[0];
    i++;
c2: if (i < resourceParameters[0x2b8]) goto b2;
    i = 0;
    goto c3;
b3: {
        EfxRibbonComponentRandomOffsetPrefixView *componentResource = (EfxRibbonComponentRandomOffsetPrefixView *)(resourceParameters + 0x108 + i * 0xd8);
        if (componentResource->textureUOffsetRandomBound == 0) element->componentTextureOffsets[i].textureUOffset = 0;
        else element->componentTextureOffsets[i].textureUOffset = Rand_NextBelow(componentResource->textureUOffsetRandomBound);
        if (componentResource->textureVOffsetRandomBound == 0) element->componentTextureOffsets[i].textureVOffset = 0;
        else element->componentTextureOffsets[i].textureVOffset = Rand_NextBelow(componentResource->textureVOffsetRandomBound);
    }
    i++;
c3: if (i < 2) goto b3;
    return 1;
}
