#include "gx_vram_load_state.h"
extern s32 GXi_DmaId;
extern void MI_WaitDma(s32 h);
extern void GX_SetBankForSubOBJExtPltt(u32 a);
void GXS_EndLoadOBJExtPltt(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForSubOBJExtPltt(gGxExtendedPaletteLoadState.subObjExtPaletteBank);
    gGxExtendedPaletteLoadState.subObjExtPaletteBank = 0;
}
