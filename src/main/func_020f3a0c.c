#include "types.h"
extern void func_020d0c20(u32 a, u32 b);
extern void func_020d0c78(u32 a, u32 b);
extern u32 func_020d0c50(u32 a);
void func_020f3a0c(u32 a, u32 b, u32 c, u32 d, u8 e)
{
    s32 v;
    if (a != 0) func_020d0c20(a, b);
    if (c == 0) return;
    switch (d) {
    case 0:
        func_020d0c78(c, e);
        break;
    case 1:
        v = func_020d0c50(c);
        v = v + e;
        if (v > 0xff) v = 0xff;
        func_020d0c78(c, (u8)v);
        break;
    case 2:
        v = func_020d0c50(c) - e;
        if (v < 0) v = 0;
        func_020d0c78(c, (u8)v);
        break;
    }
}
