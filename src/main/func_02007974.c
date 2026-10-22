#include "types.h"

typedef struct T {
    u8 pad[0x84];
    void *wait;
} T;

typedef struct { u32 w0, w4; T *owner; s32 count; } M;

extern struct { u32 w0; T *cur; } data_0211e9c8;

extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_020072d4(void *);
extern void func_02007a90(T *, M *);

void func_02007974(M *m)
{
    u32 s = func_02008b2c();
    T *t = data_0211e9c8.cur;

    for (;;) {
        if (m->owner == 0) {
            m->owner = t;
            m->count++;
            func_02007a90(t, m);
            break;
        }
        if (m->owner == t) {
            m->count++;
            break;
        }
        t->wait = m;
        func_020072d4(m);
        t->wait = 0;
    }
    func_02008b40(s);
}
