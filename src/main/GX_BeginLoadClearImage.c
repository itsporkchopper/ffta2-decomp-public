#include "types.h"

extern u32 GX_ResetBankForClearImage(void);
extern struct { u32 mode; u32 p4; u32 p8; u32 pc; u32 addr; } gGxTextureLoadState;

void GX_BeginLoadClearImage(void)
{
    u32 m = GX_ResetBankForClearImage();
    gGxTextureLoadState.mode = m;
    switch (m) {
    case 2:
    case 3:
        gGxTextureLoadState.addr = 0x6800000;
        break;
    case 8:
    case 12:
        gGxTextureLoadState.addr = 0x6840000;
        break;
    case 1:
        gGxTextureLoadState.addr = 0x67e0000;
        break;
    case 4:
        gGxTextureLoadState.addr = 0x6820000;
        break;
    default:
        break;
    }
}
