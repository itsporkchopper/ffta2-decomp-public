#include "types.h"

typedef struct {
    u32 a;
    u32 b;
    u8 c;
    u8 pad[3];
    u32 d;
    u32 e;
} G;

extern G data_02127f14;
extern s32 func_02023f40(void);
extern s32 func_02023424(u32, u32, u32, u32);
extern void func_02090ed0(u32);
extern s32 func_02090f08(void);
extern s32 func_02090f60(void);
extern u32 Mem_AllocSigned(u32, u32);
extern void MI_CpuFill8(u32, u32, u32);

s32 func_02023db0(void)
{
    s32 r = 0;

    if (data_02127f14.b != 0) {
        if (func_02023f40() == 3) {
            return r;
        }
        data_02127f14.c = 0;
        r = func_02023424(0, 0, 0, data_02127f14.b);
    }
    func_02090ed0(1);
    if (func_02090f08() != 0 && func_02090f60() != 0) {
        data_02127f14.e = Mem_AllocSigned(3, func_02090f60() << 3);
        MI_CpuFill8(data_02127f14.e, 0, func_02090f60() << 3);
    }
    return r;
}
