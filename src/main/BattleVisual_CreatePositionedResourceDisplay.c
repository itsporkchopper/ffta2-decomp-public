#include "types.h"
typedef struct { u32 displayResourceBaseAddress, animationResourceBaseAddress, rootDisplayNodeAddress, pc, textureBaseByteOffset, paletteBaseByteOffset, f18, displayContextAddress; } BattlePositionedDisplayInstancePrefixView;
typedef struct { u32 f0, f4; u32 p8; u32 displayKind; BattlePositionedDisplayInstancePrefixView *displayInstance; u32 animationTimeBits, animationEndTimeBits; float animationTimeStep; s16 positionX, positionY, f24; u8 p26[3]; u8 displayResourceId, p2a[6]; u8 displayKey; } PositionedIndicatorDisplaySlotView;
typedef struct { u8 p[0x18]; void *textureBaseResolver; } PositionedIndicatorTextureNodePrefixView;
typedef struct { u8 p[0x6b8]; u32 displayResourceListAddress; u8 p2[0x2c]; u32 resourcePaletteBaseByteOffset; } PositionedIndicatorContextPrefixView;
extern BOOL BattleVisual_AcquireDisplayResource(PositionedIndicatorContextPrefixView *, u32);
extern void BattleVisual_CalculateDisplayOverlapOffset(PositionedIndicatorContextPrefixView *, u16 *, u32, s16 *);
extern PositionedIndicatorDisplaySlotView *BattleVisual_CreateDisplayInstance(PositionedIndicatorContextPrefixView *, u32, u32, u32, u32);
extern u8 *List_FindByKey(u32, u32);
extern PositionedIndicatorTextureNodePrefixView *Graphics_FindDisplayInstanceNode(BattlePositionedDisplayInstancePrefixView *, u32);
extern void BattleVisual_GetDisplayTextureAddress();
extern void BattleVisual_GetSharedResourceTextureAddress();
typedef struct { u16 positionXBits, positionYBits; } PositionedIndicatorXYBits;
typedef struct { u16 a, b, c; } Pt3;
BOOL BattleVisual_CreatePositionedResourceDisplay(PositionedIndicatorContextPrefixView *displayContext, u32 resourceDisplayKind, u16 *positionWords, u32 displayKey)
{
    s16 overlapOffset[3];
    u32 displayResourceId;
    u32 animationResourceIndex;
    PositionedIndicatorDisplaySlotView *createdDisplay;
    if (resourceDisplayKind < 13) {
        displayResourceId = resourceDisplayKind + 71;
        if (resourceDisplayKind == 2) animationResourceIndex = 7; else animationResourceIndex = 4;
    } else {
        displayResourceId = resourceDisplayKind - 13;
        switch (displayResourceId) {
        case 0: case 1: case 2: case 3: case 9: case 10: case 11: case 12: case 13: case 17: case 21: case 23: case 24: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 35: case 37: case 39: case 41: case 43: case 45: case 46: case 48: case 70:
            animationResourceIndex = 2;
            break;
        case 4: case 5: case 6: case 7: case 8: case 14: case 15: case 16: case 18: case 19: case 20: case 22: case 25: case 26: case 34: case 36: case 38: case 40: case 42: case 44: case 47: case 49: case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59: case 60: case 61: case 62: case 63: case 64: case 65: case 66: case 67: case 68: case 69: case 71: case 72:
            animationResourceIndex = 3;
            break;
        default:
            return 0;
        }
    }
    if (BattleVisual_AcquireDisplayResource(displayContext, displayResourceId) == 0) return 0;
    BattleVisual_CalculateDisplayOverlapOffset(displayContext, positionWords, displayKey, overlapOffset);
    createdDisplay = BattleVisual_CreateDisplayInstance(displayContext, resourceDisplayKind, 0, animationResourceIndex, 6);
    if (createdDisplay == 0) return 0;
    createdDisplay->displayKey = displayKey;
    *(PositionedIndicatorXYBits *)&createdDisplay->positionX = *(PositionedIndicatorXYBits *)positionWords;
    createdDisplay->f24 = positionWords[2];
    createdDisplay->positionX = createdDisplay->positionX + overlapOffset[0];
    createdDisplay->positionY = createdDisplay->positionY + overlapOffset[1];
    createdDisplay->displayResourceId = displayResourceId;
    createdDisplay->displayInstance->textureBaseByteOffset = *(u32 *)(List_FindByKey(displayContext->displayResourceListAddress, displayResourceId) + 0x10);
    createdDisplay->displayInstance->paletteBaseByteOffset = displayContext->resourcePaletteBaseByteOffset;
    createdDisplay->displayInstance->displayContextAddress = (u32)displayContext;
    switch (animationResourceIndex) {
    case 4:
        Graphics_FindDisplayInstanceNode(createdDisplay->displayInstance, 2)->textureBaseResolver = BattleVisual_GetDisplayTextureAddress;
        break;
    case 7:
        Graphics_FindDisplayInstanceNode(createdDisplay->displayInstance, 2)->textureBaseResolver = BattleVisual_GetDisplayTextureAddress;
        break;
    case 2:
        Graphics_FindDisplayInstanceNode(createdDisplay->displayInstance, 4)->textureBaseResolver = BattleVisual_GetSharedResourceTextureAddress;
        Graphics_FindDisplayInstanceNode(createdDisplay->displayInstance, 8)->textureBaseResolver = BattleVisual_GetDisplayTextureAddress;
        Graphics_FindDisplayInstanceNode(createdDisplay->displayInstance, 12)->textureBaseResolver = BattleVisual_GetDisplayTextureAddress;
        break;
    case 3:
        Graphics_FindDisplayInstanceNode(createdDisplay->displayInstance, 4)->textureBaseResolver = BattleVisual_GetSharedResourceTextureAddress;
        Graphics_FindDisplayInstanceNode(createdDisplay->displayInstance, 8)->textureBaseResolver = BattleVisual_GetDisplayTextureAddress;
        Graphics_FindDisplayInstanceNode(createdDisplay->displayInstance, 12)->textureBaseResolver = BattleVisual_GetDisplayTextureAddress;
        break;
    }
    createdDisplay->displayInstance->f18 = 0x1b;
    return 1;
}
