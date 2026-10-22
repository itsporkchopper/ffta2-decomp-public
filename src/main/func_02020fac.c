#include "types.h"

extern s32 data_021277ec;
extern s8 data_021277e5;
extern s32 func_02009eec(s32);
extern void func_02009b4c(s32, s32, s32, s32);
extern u32 func_0200a2e4(void);
extern u32 func_0200a0bc(u32);
extern void func_0200a278(u32);

void func_02020fac(void)
{
    u32 s;
    s32 i;

    if (data_021277ec != 0) {
        return;
    }
    i = 0;
    while (func_02009eec(i) != 0) {
    }
    func_02009b4c(3, 0, 1, 0);
    s = func_0200a2e4();
    func_0200a0bc(1);
    func_0200a278(s);
    data_021277e5 = 2;
}
