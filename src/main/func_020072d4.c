#include "types.h"

typedef struct T {
    u8 pad0[0x64];
    u32 state;
    u8 pad68[0x10];
    void *q78;
} T;

extern struct { u8 pad[8]; T **cur; } data_0211e9a4;

extern u32 func_02008b2c(void);
extern void func_02006c4c(void *, T *);
extern void func_02006e24(void);
extern void func_02008b40(u32);

void func_020072d4(void *q)
{
    u32 s = func_02008b2c();
    T *t = *data_0211e9a4.cur;

    if (q != 0) {
        t->q78 = q;
        func_02006c4c(q, t);
    }
    t->state = 0;
    func_02006e24();
    func_02008b40(s);
}
