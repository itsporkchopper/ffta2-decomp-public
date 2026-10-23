#include "types.h"
extern void func_0201f558();
extern void func_02093a8c();
extern void func_02093e0c();
extern void func_020d3a80();
s32 func_02093c6c(s32 a)
{
    s32 n;
    if (a == 10) {
        func_0201f558(0);
        return 3;
    }
    if (a == 13) a = 10;
    if (a <= 0) a = 1;
    n = a - 1;
    func_02093a8c(0xffff, 0, 0);
    if (a == 12) {
        func_02093e0c(0x2b);
    } else {
        func_02093e0c((u16)(n + 0x20));
    }
    func_020d3a80(0);
    if (a == 12) {
        func_0201f558(8);
    } else {
        func_0201f558((u16)(n + 1));
    }
    return 2;
}
