#include "types.h"

typedef struct T T;
typedef struct { u32 w0, w4; T *owner; s32 count; } M;

extern struct { u32 w0; T *cur; } data_0211e9c8;

extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_02007324(void *);
extern void func_02007ab4(T *, M *);

void func_020079f8(M *m)
{
    u32 s = func_02008b2c();
    T *t = data_0211e9c8.cur;

    if (m->owner == t) {
        if (--m->count == 0) {
            func_02007ab4(t, m);
            m->owner = 0;
            func_02007324(m);
        }
    }
    func_02008b40(s);
}
