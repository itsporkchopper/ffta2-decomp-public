#include "types.h"
extern void func_02027e84(u32, u32);
extern void func_02027eb4(u32, u32);
void func_020d0f1c(u32 a, u32 b)
{
    if (b != 0) {
        func_02027e84(a, 1);
        func_02027eb4(a, 0);
    } else {
        func_02027e84(a, 0);
        func_02027eb4(a, 1);
    }
}
