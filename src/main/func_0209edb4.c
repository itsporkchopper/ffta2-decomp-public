#include "types.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern void func_020ec800(u32 a, u32 b);
extern void func_020ec85c(void);
s32 func_0209edb4(S *s, u8 *a) {
    func_020ec800(1, a[2] == 0);
    s->f1c = func_020ec85c;
    return 0x2a;
}
