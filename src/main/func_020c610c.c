#include "types.h"

typedef struct { u8 pad[0xc0]; void *c0; } Q;

extern u8 *func_020672ec(void);
extern Q *func_0205d828(u8 *p, u32 a);
extern u32 func_020b4e18(u32 a, u32 b);
extern s32 func_020b5278(u32 a, u32 b);
extern void func_0205d83c(Q *q, u8 *d, u8 *e);
extern s32 func_020934d0(void *c0, u32 b, u32 c, u8 *d, u8 *e, u32 n);
extern s32 func_020c09ec(Q *q, u32 a, u32 b, u32 n);

s32 func_020c610c(s32 a, u32 b, u32 c, u8 *d, u8 *e)
{
    Q *q;
    s32 n;
    q = func_0205d828(func_020672ec() + 0x9db8, *(u32 *)a);
    n = func_020b5278(func_020b4e18(*(u32 *)a, 1), 0x34);
    a = 0;
    if (q->c0 == 0) {
        func_0205d83c(q, d, e);
        a = 1;
        goto done;
    }
    goto cond;
body:
    a = func_020934d0(q->c0, b, c, d, e, (u16)n);
    if (a != 0 && func_020c09ec(q, d[0], e[0], (u16)n) != 0) {
        goto done;
    }
    n--;
cond:
    if (n >= 0) goto body;
done:
    return a;
}
