#ifndef FFTA2_MAP_LAYER_RESOURCES_H
#define FFTA2_MAP_LAYER_RESOURCES_H

#include "assert_size.h"
#include "graphics_quad_material.h"
#include "types.h"

typedef struct {
    u16 width, height;
    u8 formatIndex;
    u8 unknown05;
    u8 pad06[2];
    u32 textureOffset;
} MapLayerTextureDescriptor;
SYSTEM_DATA_ASSERT_SIZE(MapLayerTextureDescriptor, 0xc);

typedef struct {
    u8 formatIndex;
    u8 unknown01;
    u16 paletteOffset;
} MapLayerPaletteDescriptor;
SYSTEM_DATA_ASSERT_SIZE(MapLayerPaletteDescriptor, 4);

typedef struct {
    u8 header[0x10];
    MapLayerTextureDescriptor entries[];
} MapLayerTextureTable;
SYSTEM_DATA_ASSERT_SIZE(MapLayerTextureTable, 0x10);

typedef struct {
    u8 header[0x10];
    MapLayerPaletteDescriptor entries[];
} MapLayerPaletteTable;
SYSTEM_DATA_ASSERT_SIZE(MapLayerPaletteTable, 0x10);

void Map_ConfigureTextureImageParameters(GraphicsQuadMaterial *material, MapLayerTextureDescriptor *imageDescriptor, u32 baseAddress);
void Map_SetGeometryPaletteSource(GraphicsQuadMaterial *material, MapLayerPaletteDescriptor *paletteDescriptor, u32 baseAddress);

#endif
