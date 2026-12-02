#include "efx_resource_node.h"

typedef struct EfxTextureDimensionThresholds { s32 powersOfTwo[11]; } EfxTextureDimensionThresholds;
const EfxTextureDimensionThresholds gEfxTextureDimensionExponentThresholds = {{1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024}};

s32 Efx_GetTextureDimensionExponent(s32 textureDimension)
{
    EfxTextureDimensionThresholds thresholds = gEfxTextureDimensionExponentThresholds;
    s32 exponent = 0;
    goto c;
b:
    if (textureDimension <= thresholds.powersOfTwo[exponent]) return exponent;
    exponent++;
c:
    if (exponent <= 10) goto b;
    return exponent;
}
