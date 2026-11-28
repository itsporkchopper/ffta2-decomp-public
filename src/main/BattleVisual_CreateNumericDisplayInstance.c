#include "types.h"
typedef struct { u32 imageResourceAddress, nodeResourceAddress, p8, pc, textureBaseByteOffset, paletteBaseByteOffset, f18; } S;
typedef struct { u32 f0, f4; u32 p8; u32 fc; S *displayInstance; u32 f14, f18; float f1c; u8 p20[8]; u8 animationVariantId; u8 p29[7]; s32 f2c; } E;
typedef struct { u8 p[0x38]; struct { u8 p[0x28]; s16 additionalTranslationX; } *parentNode; } BattleNumericDisplayNodeParentPrefixView;
extern E *BattleVisual_CreateDisplayInstance(void *, u8, u32, u32, u32);
extern BattleNumericDisplayNodeParentPrefixView *Graphics_FindDisplayInstanceNode(S *, u32);
extern s32 Graphics_SetDisplayInstanceNumber(S *, u32, u32, u32);
extern s32 Graphics_CountDisplayNodeSiblings(BattleNumericDisplayNodeParentPrefixView *);
#pragma opt_propagation off
E *BattleVisual_CreateNumericDisplayInstance(u8 *displayContext, u32 numericValue, u32 c, u8 animationVariantId)
{
    E *displayEntry;
    BattleNumericDisplayNodeParentPrefixView *numberNode;
    s32 r;
    u32 numberNodeId = 4; u32 nodeResourceIndex, o;
    o = c;
    if (o) o = c;
    switch (o) { default: nodeResourceIndex = 0; break; case 0: nodeResourceIndex = 1; }
    displayEntry = BattleVisual_CreateDisplayInstance(displayContext, c != 0, animationVariantId, nodeResourceIndex, 5);
    if (displayEntry == 0) return 0;
    displayEntry->displayInstance->textureBaseByteOffset = *(u32 *)(displayContext + 0x6e0);
    displayEntry->displayInstance->paletteBaseByteOffset = *(u32 *)(displayContext + 0x6e4);
    numberNode = Graphics_FindDisplayInstanceNode(displayEntry->displayInstance, numberNodeId);
    r = Graphics_SetDisplayInstanceNumber(displayEntry->displayInstance, numberNodeId, numericValue, 0);
    displayEntry->displayInstance->f18 = 0x1b;
    r = Graphics_CountDisplayNodeSiblings(numberNode) - r;
    displayEntry->animationVariantId = animationVariantId;
    numberNode->parentNode->additionalTranslationX = (-(r << 3)) >> 1;
    return displayEntry;
}
