#include "gx_vram_load_state.h"
extern s32 GXi_DmaId;
extern void MI_WaitDma(s32 h);
extern void GX_SetBankForTexPltt(u32 a);
void GX_EndLoadTexPltt(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForTexPltt(gGxTextureLoadState.texturePaletteBank);
    gGxTextureLoadState.texturePaletteBank = 0;
    gGxTextureLoadState.texturePaletteBase = 0;
}
