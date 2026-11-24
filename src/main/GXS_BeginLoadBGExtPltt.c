#include "types.h"
extern u32 gGxExtendedPaletteLoadState;
extern u32 GX_ResetBankForSubBGExtPltt(void);
void GXS_BeginLoadBGExtPltt(void)
{
    gGxExtendedPaletteLoadState = GX_ResetBankForSubBGExtPltt();
}
