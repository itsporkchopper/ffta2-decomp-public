#include "types.h"
typedef struct { u8 p[0x12]; u8 f12; } Q;
extern s32 func_020faf54(void *);
extern s32 func_0205d368(u8 *, void *, void *, void *);
extern Q *func_020fae00(void *, u32, u32);
extern Q *func_020fae50(void *, u32, u32);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
s32 func_020faea8(void *o, s32 a, u8 *b, u8 *c)
{
    u8 buf[20];
    s32 i;
    Q *q;
    if (func_020faf54(c) == 0) return 0;
    a = func_0205d368(buf, c, (void *)a, b);
    i = 0;
    b = buf;
    c = buf + 1;
    goto cond;
body:
    q = func_020fae00(o, b[i * 2], c[i * 2]);
    goto test;
inner:
    if (q->f12 == 0) return 1;
    q = func_020fae50(q, b[i * 2], c[i * 2]);
test:
    if (q != 0) goto inner;
    i++;
cond:
    if (i < a) goto body;
    return 0;
}
