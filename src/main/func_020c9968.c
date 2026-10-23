#include "types.h"

typedef struct N {
    struct N *next;
    u8 pad[0x10];
    s32 f14;
    u32 f18;
} N;
typedef struct { u8 pad[4]; s16 h4; } H;

extern H *func_020ca0dc(void *);
extern void func_020c7128(N *, s32 *, s32 *);

s32 func_020c9968(void *a, u32 fl)
{
    N *n;
    s32 vx, vy;
    u32 f4, f8, f1, f2, f40, f10;
    func_020ca0dc(a);
    f4 = fl & 4;
    f8 = fl & 8;
    f1 = fl & 1;
    f2 = fl & 2;
    f40 = fl & 0x40;
    f10 = fl & 0x10;
    goto cond;
body:
    func_020c7128(n, &vx, &vy);
    if (f1 != 0) {
        if (f4 != 0 && vx < 0) goto next;
        if (f8 != 0 && vy < 0) goto next;
    }
    if (f2 != 0) {
        if (f4 != 0 && vx > 0) goto next;
        if (f8 != 0 && vy > 0) goto next;
    }
    if ((n->f18 & 0x40) != 0 && f10 != 0) goto next;
    if ((n->f18 & 0x80) != 0 && f10 != 0) goto next;
    if ((n->f18 & 0x20) != 0 && f40 == 0) goto next;
    n->f14 = -1;
next:
    n = n->next;
cond:
    if (n != 0) goto body;
    return func_020ca0dc(a)->h4;
}
