#include "gx_vram_load_state.h"
extern s32 GXi_DmaId;
extern void MI_WaitDma(s32 h);
extern void GX_SetBankForBGExtPltt(u32 a);
void GX_EndLoadBGExtPltt(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForBGExtPltt(gGxExtendedPaletteLoadState.bgExtPaletteBank);
    gGxExtendedPaletteLoadState.bgExtPaletteBank = 0;
    gGxExtendedPaletteLoadState.bgExtPaletteBase = 0;
    gGxExtendedPaletteLoadState.bgExtPaletteBankOffset = 0;
}
