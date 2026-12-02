#include "types.h"
#pragma opt_propagation off
typedef struct { u32 u, v; } EfxTextureCoordinatePair;

void Efx_ScaleAndBiasTextureCoordinates(EfxTextureCoordinatePair *sourceCoordinates, EfxTextureCoordinatePair *outputCoordinates, EfxTextureCoordinatePair *uvScaleFx12, s32 pairCount) {
    s32 i = 0;
    goto cond;
body:
    {
        u32 sourceU = sourceCoordinates->u;
        u32 uScaleFx12 = uvScaleFx12->u;
        u32 vScaleFx12 = uvScaleFx12->v;
        u32 scaledU = (sourceU * uScaleFx12) >> 12;
        u32 sourceV = sourceCoordinates->v;
        u32 scaledV = (sourceV * vScaleFx12) >> 12;
        outputCoordinates->u = scaledU - 0x800;
        outputCoordinates->v = scaledV - 0x800;
    }
    i++;
    sourceCoordinates++;
    outputCoordinates++;
cond:
    if (i < pairCount) goto body;
}
