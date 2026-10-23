#include "types.h"
extern s32 func_020085bc(void);
extern u64 func_02008634(void);
extern u64 func_02019cf4(u64 a, u64 b);
extern void func_02113dec(void);
extern struct { u32 a; u32 b; u64 c; u64 d; } data_02132e84;
void func_02113ea0(void)
{
    u64 now;
    s32 n;
    if (func_020085bc() == 0 || data_02132e84.b == 0) return;
    if (data_02132e84.a != 0) {
        data_02132e84.c = func_02008634();
        return;
    }
    now = func_02008634();
    if (now > data_02132e84.c) {
        data_02132e84.d += now - data_02132e84.c;
        n = (s32)func_02019cf4(data_02132e84.d << 6, 0x1ff6210);
        if (n > 0) {
            data_02132e84.d -= ((u64)((s64)n * 0x1ff6210)) >> 6;
            goto cond;
        body:
            func_02113dec();
            n--;
        cond:
            if (n > 0) goto body;
        }
    }
    data_02132e84.c = now;
}
