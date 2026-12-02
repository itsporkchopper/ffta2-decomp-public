#include "map_layer_render_state.h"

typedef struct { u8 p[0xac]; s32 polygonMode; u8 red, green, blue; } MapLayerRenderSourcePrefixView;
extern void MTX_Identity33_(void *matrix);
extern void MTX_Scale33_(void *, s32, s32, s32);
extern u16 Color_PackAlphaModulatedBgr555(void *);
void Map_BuildLayerRenderState(MapLayerRenderState *renderStateOut, void *layerContext)
{
    MapLayerRenderSourcePrefixView *layer = layerContext;
    MTX_Identity33_(renderStateOut->transformMatrix);
    MTX_Scale33_(renderStateOut->transformMatrix, 0x1000, 0x1000, 0x80000);
    renderStateOut->translation.x = 0;
    renderStateOut->translation.y = 0;
    renderStateOut->translation.z = 0;
    if (layer->polygonMode == 0) {
        renderStateOut->packedVertexColor = Color_PackAlphaModulatedBgr555(&layer->red);
        return;
    }
    renderStateOut->packedVertexColor = layer->red | (layer->green << 5) | (layer->blue << 10);
}
