#include "types.h"
extern u8 *func_020bd270(void);
extern void func_020bd3a0(u32);
extern void func_020bd3c0(u32);
extern void func_020bd3e0(u32);
extern void func_020bd400(u32);
s32 SaveData_AdjustSelectedByteCounter(u32 a, u32 b)
{
    u32 old;
    u32 n;
    switch (a) {
    case 0:
        old = func_020bd270()[0x25e4];
        func_020bd3a0(b);
        n = func_020bd270()[0x25e4];
        break;
    case 1:
        old = func_020bd270()[0x25e5];
        func_020bd3c0(b);
        n = func_020bd270()[0x25e5];
        break;
    case 2:
        old = func_020bd270()[0x25e6];
        func_020bd3e0(b);
        n = func_020bd270()[0x25e6];
        break;
    case 3:
        old = func_020bd270()[0x25e7];
        func_020bd400(b);
        n = func_020bd270()[0x25e7];
        break;
    default:
        return 0;
    }
    return old != n;
}
