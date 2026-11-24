#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; } G;
extern G data_0211e900;
extern s32 GXi_DmaId;
extern void MI_WaitDma(s32 h);
extern void GX_SetBankForBGExtPltt(u32 a);
void GX_EndLoadBGExtPltt(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForBGExtPltt(data_0211e900.f14);
    data_0211e900.f14 = 0;
    data_0211e900.f10 = 0;
    data_0211e900.fc = 0;
}
