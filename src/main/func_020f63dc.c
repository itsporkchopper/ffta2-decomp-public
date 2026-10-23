#include "types.h"
typedef struct { u16 h[16]; u8 pad[1]; u8 f; } L;
typedef struct { u8 pad[0x13a0]; L l; } W;
extern W *func_020bca7c(void);
extern void *func_020f21b8(u32);
extern s32 func_020f22b0(void *);
s32 func_020f63dc(void)
{
    L *p;
    s32 i;
    u8 n;
    p = &func_020bca7c()->l;
    if (p->f & 1) return 0;
    if (p->h[0] == 0) return 1;
    n = 0;
    i = 0;
    goto cond;
body:
    if (p->h[i] == 0) goto done;
    if (func_020f22b0(func_020f21b8(p->h[i])) == 0) n++;
    i++;
cond:
    if (i < 8) goto body;
done:
    if (n >= 2) return 0;
    return 1;
}
