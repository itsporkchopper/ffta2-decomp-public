#include "types.h"
typedef struct { u32 id; s32 (*fn)(void *, u32); } T;
s32 func_0203c094(void *a, u32 id, T *t, s32 n)
{
    s32 i;
    s32 r;
    r = -1;
    i = 0;
    goto cond;
body:
    if (t->id == id) {
        r = t->fn(a, id);
        goto done;
    }
    i++;
    t++;
cond:
    if (i < n) goto body;
done:
    return r;
}
