#include "gx_vram_load_state.h"
extern u32 GX_ResetBankForSubBGExtPltt(void);
void GXS_BeginLoadBGExtPltt(void)
{
    gGxExtendedPaletteLoadState.subBgExtPaletteBank = GX_ResetBankForSubBGExtPltt();
}
