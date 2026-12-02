#include "gx_vram_load_state.h"

extern u32 GX_ResetBankForClearImage(void);

void GX_BeginLoadClearImage(void)
{
    u32 mode = GX_ResetBankForClearImage();
    gGxTextureLoadState.clearImageBank = mode;
    switch (mode) {
    case 2:
    case 3:
        gGxTextureLoadState.clearImageBase = 0x6800000;
        break;
    case 8:
    case 12:
        gGxTextureLoadState.clearImageBase = 0x6840000;
        break;
    case 1:
        gGxTextureLoadState.clearImageBase = 0x67e0000;
        break;
    case 4:
        gGxTextureLoadState.clearImageBase = 0x6820000;
        break;
    default:
        break;
    }
}
