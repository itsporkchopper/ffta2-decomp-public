#include "types.h"
typedef struct { u8 pad[0xd]; u8 f; } C;
extern s32 func_0202ff78(s32);
s32 EfxSequence_IsTagActive(C **l, s32 v) {
    s32 i;
    if (l == 0) return 0;
    i = 0;
    goto cond;
body:
    { C *p = l[i]; if (p != 0 && p->f == v) return 1; }
    i++;
cond:
    if (i < 0x18) goto body;
    return func_0202ff78(v);
}
