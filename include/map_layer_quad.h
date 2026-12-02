#ifndef FFTA2_MAP_LAYER_QUAD_H
#define FFTA2_MAP_LAYER_QUAD_H

#include "assert_size.h"
#include "types.h"

typedef struct {
    s16 x, y, z;
    s16 textureU, textureV;
    u16 unknown0a;
} MapLayerQuadVertex;
SYSTEM_DATA_ASSERT_SIZE(MapLayerQuadVertex, 0xc);

typedef struct {
    MapLayerQuadVertex vertices[4];
    u16 unknown30;
    u8 textureIndex, paletteIndex, alpha, vertexZMode, visibilityBitIndex, translationZ;
    u16 useIndividualDrawing : 1;
    u16 polygonIdSelector : 8;
    u16 unknown38Bits : 7;
    u16 cachedVertexZ;
} MapLayerQuad;
SYSTEM_DATA_ASSERT_SIZE(MapLayerQuad, 0x3c);

typedef struct {
    u8 header[8];
    u16 quadCount;
    u16 unknown0a;
    MapLayerQuad quads[];
} MapLayerQuadSection;
SYSTEM_DATA_ASSERT_SIZE(MapLayerQuadSection, 0xc);

#endif
