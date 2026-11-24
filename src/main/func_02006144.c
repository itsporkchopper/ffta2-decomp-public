#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } G;
extern G data_0211e91c;
extern s32 GXi_DmaId;
extern void MI_WaitDma(s32 h);
extern void GX_SetBankForTex(u32 a);
void func_02006144(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    GX_SetBankForTex(data_0211e91c.f14);
    data_0211e91c.f1c = 0;
    data_0211e91c.f18 = 0;
    data_0211e91c.f4 = 0;
    data_0211e91c.f14 = 0;
}
