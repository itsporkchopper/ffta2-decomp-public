#include "types.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 func_020a2aac(u32 a);
extern void func_020a2a08(u32 a);
s32 func_0209f094(S *s, u8 *a) {
    u32 n = 1;
    if (a[2] != 0) n = 2;
    if (func_020a2aac(n) != 0) return 0x10;
    func_020a2a08(n);
    s->f8 = n;
    return 0x28;
}
