#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } G;
extern G data_0211e91c;
extern s32 GXi_DmaId;
extern void MI_WaitDma(s32 h);
extern void GX_SetBankForTexPltt(u32 a);
void GX_EndLoadTexPltt(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForTexPltt(data_0211e91c.fc);
    data_0211e91c.fc = 0;
    data_0211e91c.f8 = 0;
}
