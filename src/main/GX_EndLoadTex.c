#include "gx_vram_load_state.h"
extern s32 GXi_DmaId;
extern void MI_WaitDma(s32 h);
extern void GX_SetBankForTex(u32 a);
void GX_EndLoadTex(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForTex(gGxTextureLoadState.textureBank);
    gGxTextureLoadState.firstBlockByteCount = 0;
    gGxTextureLoadState.secondBankBase = 0;
    gGxTextureLoadState.firstBankBase = 0;
    gGxTextureLoadState.textureBank = 0;
}
