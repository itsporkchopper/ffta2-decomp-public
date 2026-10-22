#include "types.h"
extern s32 data_0211b984;
extern u32 data_0211e900;
extern void func_020091fc(s32 h);
extern void func_02004200(u32 a);
void func_02005eac(void)
{
    if (data_0211b984 != -1) {
        func_020091fc(data_0211b984);
    }
    func_02004200(data_0211e900);
    data_0211e900 = 0;
}
