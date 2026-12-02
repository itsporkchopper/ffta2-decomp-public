#include "gx_texture_load_page_layout.h"
#include "gx_vram_load_state.h"
extern u32 GX_ResetBankForTex(void);
void GX_BeginLoadTex(void)
{
    u32 bank = GX_ResetBankForTex();
    gGxTextureLoadState.textureBank = bank;
    gGxTextureLoadState.firstBankBase = gGxTextureFirstBankPageBaseView[bank].firstBankPage << 12;
    gGxTextureLoadState.secondBankBase = gGxTextureFirstBankPageBaseView[bank].secondBankPage << 12;
    gGxTextureLoadState.firstBlockByteCount = gGxTextureFirstBankPageBaseView[bank].firstBlockPageCount << 12;
}

GxTextureLoadState gGxTextureLoadState;
