#include "map_layer_resources.h"

extern const u32 gMapTextureFormatMap[8];
extern const u32 gMapTextureWidthCodes[8];
extern const u32 gMapTextureHeightCodes[8];

#pragma push
#pragma opt_propagation off
void Map_ConfigureTextureImageParameters(GraphicsQuadMaterial *material, MapLayerTextureDescriptor *imageDescriptor, u32 baseAddress)
{
    u32 textureWidthCode = 0;
    u32 textureHeightCode = 0;
    u32 i = 0;
    u32 v;
    u32 transparentPaletteZero = 1;
    v = (u32)(u16)imageDescriptor->width << 13 >> 16;
    goto c1;
l1:
    if (v & 1) {
        textureWidthCode = gMapTextureWidthCodes[i];
        goto d1;
    }
    v = (v << 15) >> 16;
    i++;
c1:
    if (i < 8) goto l1;
d1:
    v = (u32)(u16)imageDescriptor->height << 13 >> 16;
    i = 0;
    goto c2;
l2:
    if (v & 1) {
        textureHeightCode = gMapTextureHeightCodes[i];
        goto d2;
    }
    v = (v << 15) >> 16;
    i++;
c2:
    if (i < 8) goto l2;
d2:
    i = imageDescriptor->formatIndex;
    if (i != 4) transparentPaletteZero = 0;
    if (material != 0) {
        material->textureFormat = gMapTextureFormatMap[i];
        material->textureWidthCode = textureWidthCode;
        material->textureHeightCode = textureHeightCode;
        material->transparentPaletteZero = transparentPaletteZero;
        material->textureBaseByteOffset = baseAddress + imageDescriptor->textureOffset;
    } else {
        u32 textureFormat = gMapTextureFormatMap[i];
        u32 textureAddress = baseAddress + imageDescriptor->textureOffset;
        *(vu32 *)0x040004a8 = (textureAddress >> 3) | (textureFormat << 26) | 0x40000000 | (textureWidthCode << 20) | (textureHeightCode << 23) | (transparentPaletteZero << 29);
    }
}
#pragma pop



void Map_SetGeometryPaletteSource(GraphicsQuadMaterial *material, MapLayerPaletteDescriptor *paletteDescriptor, u32 baseAddress)
{
    if (material != 0) {
        material->paletteAddressFormat = gMapTextureFormatMap[paletteDescriptor->formatIndex];
        material->paletteBaseByteOffset = baseAddress + paletteDescriptor->paletteOffset;
        return;
    }
    {
        u32 k = gMapTextureFormatMap[paletteDescriptor->formatIndex];
        u32 addressShift = 4 - (k == 2);
        *(vu32 *)0x40004ac = (baseAddress + paletteDescriptor->paletteOffset) >> addressShift;
    }
}


const u32 gMapTextureFormatMap[8] = {0, 1, 2, 3, 4, 5, 6, 7};
const u32 gMapTextureWidthCodes[8] = {0, 1, 2, 3, 4, 5, 6, 7};
const u32 gMapTextureHeightCodes[8] = {0, 1, 2, 3, 4, 5, 6, 7};
