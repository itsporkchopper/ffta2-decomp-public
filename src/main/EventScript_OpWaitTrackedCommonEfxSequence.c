#include "types.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 func_02091608(void);
extern s32 func_0209789c(u32 a);
s32 EventScript_OpWaitTrackedCommonEfxSequence(S *s, u8 *a) {
    if (func_02091608() == 0) return 0x10;
    if (func_0209789c(a[2]) != 0) return 0x10;
    s->f1c = func_0209789c;
    s->f8 = a[2];
    return 0x16;
}
