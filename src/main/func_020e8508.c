#include "types.h"

typedef struct O { u8 pad[0x1c]; u32 f1c; } O;
extern s32 func_021013e4(void);
extern void func_020835a4(s32 a, s32 b, s32 c, u32 d);
extern void *func_02030214(u32 a, s32 b);
extern void MI_CpuFill8(void *p, s32 a, u32 b);
extern void DC_FlushRange(void *p, u32 a);
extern void func_02005820(void *p, s32 a, u32 b);
extern void func_02030454(void *p);
extern void func_020e858c(void *o);

void func_020e8508(O *o)
{
    void *h;
    if (o->f1c != 0) {
        if (func_021013e4() != 0x13) {
            func_020835a4(0xd, 0, 0, o->f1c);
        } else {
            h = func_02030214(o->f1c, 2);
            MI_CpuFill8(h, 0, o->f1c);
            DC_FlushRange(h, o->f1c);
            func_02005820(h, 0, o->f1c);
            func_02030454(h);
        }
    }
    func_020e858c(o);
}
