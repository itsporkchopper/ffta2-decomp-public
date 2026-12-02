#ifndef FFTA2_GRAPHICS_QUAD_MATERIAL_H
#define FFTA2_GRAPHICS_QUAD_MATERIAL_H

#include "assert_size.h"
#include "types.h"

typedef struct {
    u32 polygonMode;
    u8 polygonAlpha;
    u8 pad5[3];
    u32 fogEnabled;
    u32 textureFormat;
    u32 textureCoordinateGenerationMode;
    u32 textureWidthCode;
    u32 textureHeightCode;
    u32 textureRepeatMode;
    u32 textureFlipMode;
    u32 transparentPaletteZero;
    u32 textureBaseByteOffset;
    u32 paletteAddressFormat;
    u32 paletteBaseByteOffset;
} GraphicsQuadMaterial;
SYSTEM_DATA_ASSERT_SIZE(GraphicsQuadMaterial, 0x34);

#endif
