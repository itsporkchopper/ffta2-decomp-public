#include "types.h"

extern BOOL func_ov007_02141e2c(u32 a);
extern void func_020b1fdc(u32 a);

u32 func_ov007_0213e70c(u32 a)
{
    if (a == 0) {
        return 0;
    }
    if (func_ov007_02141e2c(a) == 0) {
        return a;
    }
    func_020b1fdc(a);
    return 0;
}
