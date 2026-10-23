#include "types.h"
typedef struct { u32 f0, f4, f8, fc; } G;
typedef struct { u32 pad[2]; u32 f8; } O;
extern G data_02131cf0;
extern O *func_0201db30(s32 a, void *fn, u32 sz, u32 n);
extern void func_0210148c(void *o);
s32 func_02101b20(u32 a, O *b)
{
    if (data_02131cf0.f8 != 0) {
        return 0;
    }
    data_02131cf0.f8 = 1;
    if (b == 0) {
        O *o = func_0201db30(3, func_0210148c, 0x1000, 0xbc);
        o->f8 = a;
    } else {
        b->f8 = a;
        func_0210148c(b);
    }
    return 1;
}
