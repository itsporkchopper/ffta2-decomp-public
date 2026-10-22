#include "types.h"

extern void func_02008d34(u16 *p);
extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_02135758(s32 a);
extern u32 data_ov013_0213e570;
extern u16 data_ov013_0213e56c;
extern u16 data_ov013_0213e56a;

#pragma opt_propagation off
s32 func_ov013_02135688(void)
{
    u16 t[3];
    s32 r;
    u16 a;
    u16 b;
    u16 c;
    u32 g;
    func_02008d34(t);
    c = t[2];
    g = *(u32 *)0x027ffc3c;
    a = t[0];
    b = t[1];
    data_ov013_0213e570 = (a + g + b + c) * 0x10dcd + 0x3039;
    data_ov013_0213e56c = 0;
    data_ov013_0213e56a = 0x65;
    func_ov013_02134a04(3);
    r = func_ov013_02135758(1);
    if (r == 0x18) {
        func_ov013_02134a14(0x18);
        func_ov013_02134a04(9);
        return 0;
    }
    if (r == 2) return 1;
    func_ov013_02134a14(r);
    func_ov013_02134a04(9);
    return 0;
}
