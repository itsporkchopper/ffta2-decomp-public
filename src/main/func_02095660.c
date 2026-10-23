#include "types.h"

extern void func_0208fa4c();
extern void func_0209001c(s32 a, s32 b, s32 c, s32 d, s32 e);

s32 func_02095660(s32 a, s32 b, u32 c, s32 d)
{
    switch (c) {
    case 0:
    default:
        func_0208fa4c(a);
        return 0x10;
    case 1:
        func_0209001c(a, b, d, 1, 0);
        break;
    case 2:
        func_0209001c(a, b, d, 1, 1);
        break;
    case 3:
        func_0209001c(a, b, d, 0, 1);
        break;
    case 4:
        func_0209001c(a, b, d, 0, 0);
        break;
    }
    return 0x15;
}
