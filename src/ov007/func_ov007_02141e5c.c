#include "types.h"

extern s32 func_ov007_02141e2c(void *p);
extern void func_ov007_02141e48(void *p);

u32 func_ov007_02141e5c(void *p)
{
    if (p == 0) return 0;
    if (func_ov007_02141e2c(p) == 0) return (u32)p;
    func_ov007_02141e48(p);
    return 0;
}
