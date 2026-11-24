#include "types.h"
extern s32 GXi_DmaId;
extern u32 data_0211e900;
extern void MI_WaitDma(s32 h);
extern void func_02004200(u32 a);
void func_02005eac(void)
{
    if (GXi_DmaId != -1) {
        MI_WaitDma(GXi_DmaId);
    }
    func_02004200(data_0211e900);
    data_0211e900 = 0;
}
