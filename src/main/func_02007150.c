#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u8 pad8[0x5c];
    u32 state;
} T;

extern struct { u8 pad[0x1c]; u32 f1c; } data_0211e9a4;

extern void func_0200762c(T *, void *, u32);
extern void func_020076fc(T *);
extern void func_020071ac(u32);

void func_02007150(T *t, u32 x)
{
    if (data_0211e9a4.f1c != 0) {
        func_0200762c(t, func_020071ac, data_0211e9a4.f1c);
        t->w4 = x;
        t->w0 |= 0x80;
        t->state = 1;
        func_020076fc(t);
    } else {
        func_020071ac(x);
    }
}
