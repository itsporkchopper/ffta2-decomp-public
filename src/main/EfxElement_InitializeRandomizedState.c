#include "types.h"
#pragma opt_common_subs off
#pragma opt_propagation off
#include "efx_node.h"
extern s32 EfxElement_InitializeCommonState(EfxElement *element, EfxNode *node, s32 emissionInputFx12);
extern void EfxElement_RefreshTransformedPosition(EfxOrthographicElement *element);
extern s32 Rand_NextBelow(s32 n);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 EfxElement_InitializeRandomizedState(EfxOrthographicElement *element, EfxNode *node, s32 emissionInputFx12)
{
    u8 *textureVOffsetRandomBounds;
    s32 zeroTextureOffset;
    u8 *textureUOffsetRandomBounds;
    s32 i;
    s32 componentResourceByteOffset;
    if (EfxElement_InitializeCommonState(&element->base, node, emissionInputFx12) == 0) return 0;
    EfxElement_RefreshTransformedPosition(element);
    textureUOffsetRandomBounds = (u8 *)&((EfxOrthographicElementResource *)element->base.elementResource)->components[0].randomUOffsetBound;
    i = 0;
    textureVOffsetRandomBounds = (u8 *)&((EfxOrthographicElementResource *)element->base.elementResource)->components[0].randomVOffsetBound;
    zeroTextureOffset = 0;
    goto cond;
body:
    {
        componentResourceByteOffset = i * sizeof(EfxElementComponentResource);
        if (*(s32 *)(textureUOffsetRandomBounds + componentResourceByteOffset) == 0) element->componentTextureOffsets[i].u = zeroTextureOffset;
        else element->componentTextureOffsets[i].u = Rand_NextBelow(*(s32 *)(textureUOffsetRandomBounds + componentResourceByteOffset));
        if (*(s32 *)(textureVOffsetRandomBounds + componentResourceByteOffset) == 0) element->componentTextureOffsets[i].v = 0;
        else element->componentTextureOffsets[i].v = Rand_NextBelow(*(s32 *)(textureVOffsetRandomBounds + componentResourceByteOffset));
    }
    i++;
cond:
    if (i < EFX_ORTHOGRAPHIC_ELEMENT_COMPONENT_COUNT) {
        zeroTextureOffset = 0;
        goto body;
    }
    return 1;
}
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
