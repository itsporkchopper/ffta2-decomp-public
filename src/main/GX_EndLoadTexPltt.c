#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } G;
extern G gGxTextureLoadState;
extern s32 GXi_DmaId;
extern void MI_WaitDma(s32 h);
extern void GX_SetBankForTexPltt(u32 a);
void GX_EndLoadTexPltt(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForTexPltt(gGxTextureLoadState.fc);
    gGxTextureLoadState.fc = 0;
    gGxTextureLoadState.f8 = 0;
}
