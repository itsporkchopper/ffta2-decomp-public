#include "types.h"

extern s32 GXi_DmaId;
extern struct { u32 mode; u32 p4; u32 p8; u32 pc; u32 addr; } gGxTextureLoadState;
extern void MI_WaitDma(s32);
extern void GX_SetBankForClearImage(u32);

void GX_EndLoadClearImage(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForClearImage(gGxTextureLoadState.mode);
    gGxTextureLoadState.mode = 0;
    gGxTextureLoadState.addr = 0;
}
