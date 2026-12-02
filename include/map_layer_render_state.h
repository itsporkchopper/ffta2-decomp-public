#ifndef FFTA2_MAP_LAYER_RENDER_STATE_H
#define FFTA2_MAP_LAYER_RENDER_STATE_H

#include "graphics_quad_transform.h"

typedef struct {
    /* The aligned byte view preserves native stack protection. */
    union {
        struct {
            u8 leadingMatrixBytes[0x20];
            s32 finalMatrixWord;
        } byteView;
        s32 transformMatrix[9];
    };
    GraphicsPositionVector translation;
    u16 packedVertexColor;
    u16 pad32;
} MapLayerRenderState;
SYSTEM_DATA_ASSERT_SIZE(MapLayerRenderState, 0x34);

void Map_BuildLayerRenderState(MapLayerRenderState *renderStateOut, void *layerContext);

#endif
