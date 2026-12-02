#include "types.h"

typedef struct {
    u8 pad[0xc];
    u16 hc;
} PairedRectListView;

typedef struct {
    u8 pad[0x85];
    u8 b85;
    u8 pad86[0x98 - 0x86];
    u32 f98_0 : 6;
    s32 f98_6 : 1;
    u32 f98_r : 25;
    u32 f9c;
    PairedRectListView *pairedRectList;
} UnitFaceTextureView;

extern void UiTexture_DrawPairedRectList(PairedRectListView *h, u32 x, u32 y, u32 depthValue, u32 unused, u32 renderContextAddress);

void UiWindow_DrawUnitFaceTexture(UnitFaceTextureView *faceTexture, u32 x, u32 y, u32 depthValue, u32 unused, u32 renderContextAddress)
{
    PairedRectListView *pairedRectList;

    if (faceTexture == 0 || (pairedRectList = faceTexture->pairedRectList) == 0) {
        return;
    }
    if (faceTexture->f98_6 != 0) {
        return;
    }
    if (faceTexture->b85 == 0) {
        pairedRectList->hc &= ~0x8000;
    } else {
        pairedRectList->hc |= 0x8000;
    }
    UiTexture_DrawPairedRectList(faceTexture->pairedRectList, x, y, depthValue, unused, renderContextAddress);
}
