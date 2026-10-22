#include "types.h"

extern s8 data_021277e7;
extern s32 func_02009eec(s32);
extern void func_02020928(void);
extern u32 func_0200a2e4(void);
extern u32 func_0200a0bc(u32);
extern void func_0200a278(u32);

void func_02020b14(void)
{
    u32 s;
    s32 i;

    if (data_021277e7 == 0) {
        return;
    }
    i = 0;
    while (func_02009eec(i) != 0) {
    }
    func_02020928();
    s = func_0200a2e4();
    func_0200a0bc(2);
    func_0200a278(s);
    func_0200a0bc(0);
}
