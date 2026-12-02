#include "gx_vram_load_state.h"
extern s32 GXi_DmaId;
extern void MI_WaitDma(s32 h);
extern void GX_SetBankForOBJExtPltt(u32 a);
void GX_EndLoadOBJExtPltt(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForOBJExtPltt(gGxExtendedPaletteLoadState.objExtPaletteBank);
    gGxExtendedPaletteLoadState.objExtPaletteBank = 0;
    gGxExtendedPaletteLoadState.objExtPaletteBase = 0;
}
