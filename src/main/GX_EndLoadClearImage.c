#include "gx_vram_load_state.h"

extern s32 GXi_DmaId;
extern void MI_WaitDma(s32);
extern void GX_SetBankForClearImage(u32);

void GX_EndLoadClearImage(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForClearImage(gGxTextureLoadState.clearImageBank);
    gGxTextureLoadState.clearImageBank = 0;
    gGxTextureLoadState.clearImageBase = 0;
}
