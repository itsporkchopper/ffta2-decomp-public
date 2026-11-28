#include "types.h"
typedef struct { u8 pad[0xc]; u16 textureFlags; } UiPairedRectTextureFlagsPrefixView;
typedef struct { u8 pad[0xdc]; UiPairedRectTextureFlagsPrefixView *pairedRectTexture; } UiPairedRectCallbackObjectPrefixView;
extern void UiTexture_DrawPairedRectList(UiPairedRectTextureFlagsPrefixView *texture, u32 x, u32 y, u32 depthValue, u32 d2, u32 renderContextAddress);
void UiObj_DrawPairedRectList(UiPairedRectCallbackObjectPrefixView *object, u32 x, u32 y, u32 depthValue, u32 d, u32 renderContextAddress)
{
    UiPairedRectTextureFlagsPrefixView *texture;
    if (object == 0 || (texture = object->pairedRectTexture) == 0) return;
    texture->textureFlags &= ~0x8000;
    UiTexture_DrawPairedRectList(object->pairedRectTexture, x, y, depthValue, d, renderContextAddress);
}
