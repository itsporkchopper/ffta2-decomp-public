#include "types.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 func_02097dec(u8 *a, u32 b);
extern void func_020941b8(void);
s32 func_0209ee34(S *s, u8 *a) {
    if (func_02097dec(a, 0) != 0) {
        s->f1c = func_020941b8;
        return 0x15;
    }
    return 0x10;
}
