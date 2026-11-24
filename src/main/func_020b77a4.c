#include "types.h"

typedef struct {
    s8 pad[2];
    s8 a;
    s8 b;
} P;

extern u32 Unit_GetProperty(void *w, s32 k);
extern P *func_020f1494(s32 v);

static inline BOOL c1(void *w)
{
    return (Unit_GetProperty(w, 8) & 1) != 0;
}

static inline BOOL c4(void *w)
{
    return (Unit_GetProperty(w, 8) & 4) != 0;
}

u8 func_020b77a4(void *w, s32 id)
{
    s32 ok = 1;
    P *p;

    if (!c1(w)) {
        if (!c4(w)) {
            ok = 0;
        }
    }
    if (ok != 0) {
        return 0x63;
    }
    p = func_020f1494(id);
    return p->b - p->a;
}
