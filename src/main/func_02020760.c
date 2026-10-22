#include "types.h"

extern s32 data_021277e8;
extern s32 data_021277ec;
extern s8 data_021277e5;

extern void func_02020288(void);
extern void func_02020fac(void);
extern void func_02020d9c(void);
extern void func_0201e204(void);

void func_02020760(void)
{
    s32 a, b;
    for (;;) {
        a = data_021277ec;
        b = data_021277e8;
        if (a != b) {
            func_02020288();
            data_021277ec = data_021277e8;
            if (data_021277e5 == 1) {
                func_02020fac();
            }
        }
        func_02020d9c();
        func_0201e204();
    }
}
