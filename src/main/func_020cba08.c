#include "types.h"

extern u32 data_02131448[];
extern u32 data_02131450[];
extern void func_0201ffe8(u32);
extern void func_0201f188(u32);

void func_020cba08(void)
{
    s32 i = 0;
    goto cond;
body:
    if (data_02131450[i] != 0) {
        func_0201ffe8(data_02131450[i]);
        data_02131450[i] = 0;
    }
    if (data_02131448[i] != 0) {
        func_0201f188(data_02131448[i]);
        data_02131448[i] = 0;
    }
    i++;
cond:
    if (i < 2) goto body;
}
