#include "types.h"
extern void func_020a18a4(s32, void *);
extern s32 func_020a1768(s32, s32);
extern void func_020a169c(u32, s32, s32, s32);
extern u8 data_0211c9a0[];
extern s32 data_0211c9a8;
extern u8 data_0212e4b0[];
void func_02084284(void){
    s32 r;
    if (data_0211c9a8 != -1) func_020a18a4(9, data_0211c9a0 + 8);
    r = func_020a1768(9, data_0212e4b0[0] << 5);
    data_0211c9a8 = r;
    func_020a169c(*(u32 *)(data_0212e4b0 + 0x14), r, data_0212e4b0[0] << 5, 0);
}
