#include "types.h"

typedef struct {
    u8 pad[0x1c];
    s32 f1c;
    u8 pad2[0x38 - 0x20];
} E;

typedef struct {
    u32 f0;
    u32 f4;
    u32 *f8;
    u8 padc[0x1c - 0xc];
    E e[1];
} T;

extern u32 func_020ea7fc(u32 n);
extern void func_02009594(void *p, s32 v, u32 n);
extern u32 *func_0201db30(void *a, void *b, s32 c, s32 d);
extern void func_020ea7c8(void *);

void func_020ea810(T *t, u32 n, void *h)
{
    u32 i;
    func_02009594(t, 0, func_020ea7fc(n));
    t->f4 = n;
    t->f8 = func_0201db30(h, func_020ea7c8, 0, 0xb9);
    t->f8[2] = (u32)t;
    i = 0;
    goto cond;
body:
    *(s32 *)((u8 *)t + i * 0x38 + 0x1c) = -1;
    i = (u16)(i + 1);
cond:
    if (i < n) goto body;
}
