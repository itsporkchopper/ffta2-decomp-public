#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} T;

extern u32 func_020ea7fc(u32 n);
extern void func_02009594(void *p, s32 v, u32 n);
extern void func_0201dcb8(u32 p);
extern void func_020a18a4(s32 a, void *b);

void func_020ea88c(T *t)
{
    u8 *base;
    u32 n;
    u32 i;
    if (t->f8 != 0) {
        func_0201dcb8(t->f8);
        t->f8 = 0;
    }
    i = 0;
    n = (u16)t->f4;
    base = (u8 *)t + 0x1c;
    goto cond;
body:
    {
        u32 off = i * 0x38;
        if (*(s32 *)(base + off) != -1) {
            func_020a18a4(1, base + off);
        }
    }
    i = (u16)(i + 1);
cond:
    if (i < n) goto body;
    func_02009594(t, 0, func_020ea7fc(n));
    t->f4 = n;
}
