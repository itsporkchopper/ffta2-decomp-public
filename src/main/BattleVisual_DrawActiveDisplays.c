#include "types.h"
typedef struct BattleActiveDisplayNodePrefixView { struct BattleActiveDisplayNodePrefixView *next; u8 p[0xc]; u32 displayInstanceAddress, animationTimeBits; u8 p1[8]; s16 positionX, positionY; u8 p2[4]; u8 animationVariantId; } BattleActiveDisplayNodePrefixView;
typedef struct { u8 p[0x24]; s32 translationX, translationY; u8 p2[4]; } BattleDisplayTransformMatrix43View;
typedef struct { u8 p[0x6ac]; BattleActiveDisplayNodePrefixView *activeDisplayHead; } BattleActiveDisplayContextPrefixView;
extern char abs_0007b800[];
extern void MTX_Identity43_(BattleDisplayTransformMatrix43View *);
extern void MTX_Scale43_(BattleDisplayTransformMatrix43View *, u32, u32, u32);
extern BOOL BattleVisual_IsNumericDisplayNode(BattleActiveDisplayNodePrefixView *);
extern void Graphics_DrawDisplayInstance(u32, BattleDisplayTransformMatrix43View *, u32, u32, u32, u32);
void BattleVisual_DrawActiveDisplays(BattleActiveDisplayContextPrefixView *displayContext)
{
    BattleDisplayTransformMatrix43View transformMatrix;
    u32 baseDrawDepthBias;
    BattleActiveDisplayNodePrefixView *displayNode;
    MTX_Identity43_(&transformMatrix);
    MTX_Scale43_(&transformMatrix, 0x1000, 0x1000, 0x80000);
    baseDrawDepthBias = (u32)abs_0007b800;
    displayNode = displayContext->activeDisplayHead;
    goto cond;
body:
    transformMatrix.translationX = displayNode->positionX;
    transformMatrix.translationY = displayNode->positionY;
    Graphics_DrawDisplayInstance(displayNode->displayInstanceAddress, &transformMatrix, displayNode->animationVariantId, displayNode->animationTimeBits, 1, BattleVisual_IsNumericDisplayNode(displayNode) ? baseDrawDepthBias + 0x4000 : baseDrawDepthBias);
    displayNode = displayNode->next;
cond:
    if (displayNode != 0) goto body;
}
