#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; } W;
extern void *func_020fadf8(void *);
extern W *func_020fad98(void *);
void *func_020fae50(void *o, u32 a, u32 b)
{
    void *p = func_020fadf8(o);
    goto cond;
body:
    {
        W *w = func_020fad98(p);
        if (a == w->a && b == w->b) return p;
    }
    p = func_020fadf8(p);
cond:
    if (p != 0) goto body;
    return 0;
}
