#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; } G;
extern G gGxExtendedPaletteLoadState;
extern s32 GXi_DmaId;
extern void MI_WaitDma(s32 h);
extern void GX_SetBankForOBJExtPltt(u32 a);
void GX_EndLoadOBJExtPltt(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForOBJExtPltt(gGxExtendedPaletteLoadState.f8);
    gGxExtendedPaletteLoadState.f8 = 0;
    gGxExtendedPaletteLoadState.f4 = 0;
}
