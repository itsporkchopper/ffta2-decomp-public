#include "gx_vram_load_state.h"
extern s32 GX_ResetBankForBGExtPltt(void);
void GX_BeginLoadBGExtPltt(void)
{
    s32 bank = GX_ResetBankForBGExtPltt();
    gGxExtendedPaletteLoadState.bgExtPaletteBank = bank;
    switch (bank) {
    case 0:
        break;
    case 0x10:
        gGxExtendedPaletteLoadState.bgExtPaletteBase = 0x6880000;
        gGxExtendedPaletteLoadState.bgExtPaletteBankOffset = 0;
        break;
    case 0x40:
        gGxExtendedPaletteLoadState.bgExtPaletteBase = 0x6894000;
        gGxExtendedPaletteLoadState.bgExtPaletteBankOffset = 0x4000;
        break;
    case 0x20:
    case 0x60:
        gGxExtendedPaletteLoadState.bgExtPaletteBase = 0x6890000;
        gGxExtendedPaletteLoadState.bgExtPaletteBankOffset = 0;
        break;
    }
}

GxExtendedPaletteLoadState gGxExtendedPaletteLoadState;
