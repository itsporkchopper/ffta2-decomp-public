#include "types.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 func_02097a24(void);
extern void func_020941b8(void);
s32 func_0209ecb8(S *s) {
    if (func_02097a24() == 0) return 0x10;
    s->f1c = func_020941b8;
    return 0x15;
}
