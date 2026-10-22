#include "types.h"

typedef struct E { void (*fn)(u32); void (*fn2)(u32); u32 arg; u32 pad; } E;
typedef struct Q { s32 head; s32 pad; E e[32]; } Q;
extern Q data_02125a3c[];
extern u32 func_02008b2c(void);
extern void func_02008b40(u32 s);
extern void func_020072d4(u32 a);

void func_0201def8(s32 idx)
{
    Q *q = &data_02125a3c[idx];
    E *e;
    s32 h;
    s32 cnt;
    u32 s;
    for (;;) {
        cnt = 0;
        goto cond;
body:
        h = q->head;
        e = &q->e[h];
        if (e->fn == 0) goto L80;
        e->fn(e->arg);
        s = func_02008b2c();
        if (e->fn2 != 0) {
            e->fn2(e->arg);
        }
        q->head = (h + 1) % 32;
        e->fn = 0;
        func_02008b40(s);
        cnt++;
cond:
        if (cnt < 0x20) goto body;
L80:
        func_020072d4(0);
    }
}
