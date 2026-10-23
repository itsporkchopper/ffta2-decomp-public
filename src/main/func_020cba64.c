#include "types.h"

extern u32 data_02131450[];
extern s32 func_02020000(u32);
extern void func_0201ffe8(u32);

s32 func_020cba64(void)
{
    s32 i = 0;
    goto cond;
body:
    if (data_02131450[i] != 0) {
        if (func_02020000(data_02131450[i]) == 0) {
            return 0;
        }
        func_0201ffe8(data_02131450[i]);
        data_02131450[i] = 0;
    }
    i++;
cond:
    if (i < 2) goto body;
    return 1;
}
