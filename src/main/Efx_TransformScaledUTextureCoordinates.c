#include "efx_element_resource.h"
#pragma opt_propagation off
typedef struct { u32 u, v; } EfxTextureCoordinatePair;

void Efx_TransformScaledUTextureCoordinates(EfxTextureCoordinatePair *sourceCoordinates, EfxTextureCoordinatePair *outputCoordinates, EfxComponentUvMapping *uvMapping, s32 pairCount) {
    s32 i = 0;
    goto cond;
body:
    {
        u32 sourceU = sourceCoordinates->u;
        u32 uSpanFx12 = uvMapping->textureUSpanFx12;
        u32 uSpanProduct = sourceU * uSpanFx12;
        u32 uOffsetFx12 = uvMapping->textureUOffsetFx12;
        u32 sourceV = sourceCoordinates->v;
        u32 transformedU = uOffsetFx12 + (uSpanProduct >> 12);
        u32 maskedV = sourceV & 0xfffff;
        u32 vOffsetFx12 = uvMapping->textureVOffsetFx12;
        outputCoordinates->u = transformedU;
        outputCoordinates->v = maskedV + vOffsetFx12;
    }
    i++;
    sourceCoordinates++;
    outputCoordinates++;
cond:
    if (i < pairCount) goto body;
}
