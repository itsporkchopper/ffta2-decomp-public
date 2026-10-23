#include "types.h"
typedef struct { u8 a, b; } Pr;
typedef struct { u8 p[0x12]; u8 f12; } Q;
extern s32 func_020faf54(void *);
extern s32 func_0205d368(Pr *, void *, void *, void *);
extern Q *func_020fae00(void *, u32, u32);
extern Q *func_020fae50(void *, u32, u32);
s32 func_020faea8(void *o, void *a, void *b, void *c)
{
    Pr buf[10];
    s32 n;
    s32 i;
    Q *q;
    if (func_020faf54(c) == 0) return 0;
    n = func_0205d368(buf, c, a, b);
    i = 0;
    goto cond;
body:
    q = func_020fae00(o, buf[i].a, buf[i].b);
    goto test;
inner:
    if (q->f12 == 0) return 1;
    q = func_020fae50(q, buf[i].a, buf[i].b);
test:
    if (q != 0) goto inner;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
