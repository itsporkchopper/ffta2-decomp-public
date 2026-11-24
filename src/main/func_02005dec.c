#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; } G;
extern G data_0211e900;
extern s32 GXi_DmaId;
extern void MI_WaitDma(s32 h);
extern void func_02003c28(u32 a);
void func_02005dec(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    func_02003c28(data_0211e900.f8);
    data_0211e900.f8 = 0;
    data_0211e900.f4 = 0;
}
