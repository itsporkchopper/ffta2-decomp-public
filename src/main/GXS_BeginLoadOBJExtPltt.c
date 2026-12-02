#include "gx_vram_load_state.h"
extern u32 GX_ResetBankForSubOBJExtPltt(void);
void GXS_BeginLoadOBJExtPltt(void)
{
    gGxExtendedPaletteLoadState.subObjExtPaletteBank = GX_ResetBankForSubOBJExtPltt();
}
