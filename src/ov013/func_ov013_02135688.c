#include "types.h"

extern void func_02008d34(u16 *p);
extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_02135758(s32 a);
extern u32 data_ov013_0213e570;
extern u16 data_ov013_0213e56c;
extern u16 data_ov013_0213e56a;

s32 func_ov013_02135688(void)
{
    u16 t[3];
    s32 r;
    func_02008d34(t);
    data_ov013_0213e570 = (t[2] + (t[1] + (t[0] + *(u32 *)0x027ffc3c))) * 0x10dcd + 0x3039;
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
