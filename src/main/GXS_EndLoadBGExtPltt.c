#include "types.h"
extern s32 GXi_DmaId;
extern u32 data_0211e900;
extern void MI_WaitDma(s32 h);
extern void GX_SetBankForSubBGExtPltt(u32 a);
void GXS_EndLoadBGExtPltt(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForSubBGExtPltt(data_0211e900);
    data_0211e900 = 0;
}
