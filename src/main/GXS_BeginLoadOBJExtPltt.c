#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; } G;
extern G gGxExtendedPaletteLoadState;
extern u32 GX_ResetBankForSubOBJExtPltt(void);
void GXS_BeginLoadOBJExtPltt(void)
{
    gGxExtendedPaletteLoadState.f18 = GX_ResetBankForSubOBJExtPltt();
}
