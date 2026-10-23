#include "types.h"
typedef struct { u32 id; s32 (*fn)(void *); } T;
s32 func_0203c094(void *a, u32 id, T *t0, s32 n)
{
    T *t = t0;
    s32 i;
    s32 r;
    r = -1;
    i = 0;
    goto cond;
body:
    if (t->id == id) {
        r = t->fn(a);
        goto done;
    }
    i++;
    t++;
cond:
    if (i < n) goto body;
done:
    return r;
}
