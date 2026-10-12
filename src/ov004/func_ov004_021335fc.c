#include "types.h"
extern u32 data_ov004_0213e0c0;
extern s32 func_ov004_02132fc0(s32 x);
extern void func_02009594(void *p, u32 v, u32 n);
extern u32 *func_0201db30(u32 a, void *f, u32 b, u32 c);
extern void func_ov004_02133508(void *);
void func_ov004_021335fc(void) {
    s32 r;
    data_ov004_0213e0c0 = 0;
    r = func_ov004_02132fc0(0xa4e4);
    func_02009594((void *)r, 0, 0xa4e4);
    func_0201db30(6, func_ov004_02133508, 0x1000, 0xa7)[2] = r;
}
