#include "types.h"
typedef struct { u8 p[0xac]; s32 polygonMode; u8 red, green, blue; } MapLayerRenderSourcePrefixView;
typedef struct { u8 transformMatrixBytes[0x24]; s32 translationX, translationY, translationZ; u16 vertexColorBgr555; } MapLayerRenderStatePrefixView;
extern void MTX_Identity33_(void);
extern void MTX_Scale33_(void *, s32, s32, s32);
extern u16 Color_PackAlphaModulatedBgr555(void *);
void Map_BuildLayerRenderState(MapLayerRenderStatePrefixView *renderStateOut, MapLayerRenderSourcePrefixView *layer)
{
    MTX_Identity33_();
    MTX_Scale33_(renderStateOut, 0x1000, 0x1000, 0x80000);
    renderStateOut->translationX = 0;
    renderStateOut->translationY = 0;
    renderStateOut->translationZ = 0;
    if (layer->polygonMode == 0) {
        renderStateOut->vertexColorBgr555 = Color_PackAlphaModulatedBgr555(&layer->red);
        return;
    }
    renderStateOut->vertexColorBgr555 = layer->red | (layer->green << 5) | (layer->blue << 10);
}
