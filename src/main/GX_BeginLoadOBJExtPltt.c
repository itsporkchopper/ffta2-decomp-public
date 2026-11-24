#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; } G;
extern G gGxExtendedPaletteLoadState;
extern s32 GX_ResetBankForOBJExtPltt(void);
void GX_BeginLoadOBJExtPltt(void)
{
    s32 v = GX_ResetBankForOBJExtPltt();
    gGxExtendedPaletteLoadState.f8 = v;
    switch (v) {
    case 0:
        return;
    case 0x20:
        gGxExtendedPaletteLoadState.f4 = 0x6890000;
        break;
    case 0x40:
        gGxExtendedPaletteLoadState.f4 = 0x6894000;
        break;
    }
}
