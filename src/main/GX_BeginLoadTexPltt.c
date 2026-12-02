#include "gx_vram_load_state.h"
extern s32 GXi_DmaId;
const u16 gGxTexturePaletteBankPageBases[8] = {
    0x0000, 0x6880, 0x6890, 0x6880, 0x6894, 0x0000, 0x6890, 0x6880,
};
extern s32 GX_ResetBankForTexPltt(void);
void GX_BeginLoadTexPltt(void)
{
    s32 bank = GX_ResetBankForTexPltt();
    gGxTextureLoadState.texturePaletteBank = bank;
    gGxTextureLoadState.texturePaletteBase = gGxTexturePaletteBankPageBases[bank >> 4] << 12;
}
