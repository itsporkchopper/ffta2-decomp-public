#include "gx_vram_load_state.h"
extern s32 GX_ResetBankForOBJExtPltt(void);
void GX_BeginLoadOBJExtPltt(void)
{
    s32 bank = GX_ResetBankForOBJExtPltt();
    gGxExtendedPaletteLoadState.objExtPaletteBank = bank;
    switch (bank) {
    case 0:
        return;
    case 0x20:
        gGxExtendedPaletteLoadState.objExtPaletteBase = 0x6890000;
        break;
    case 0x40:
        gGxExtendedPaletteLoadState.objExtPaletteBase = 0x6894000;
        break;
    }
}
