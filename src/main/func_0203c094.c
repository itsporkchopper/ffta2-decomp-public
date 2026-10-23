#include "types.h"
typedef struct { u32 id; u32 fn; } T;
s32 func_0203c094(void *a, u32 id, T *t, s32 n)
{
    s32 i;
    s32 r;
    r = -1;
    i = 0;
    goto cond;
body:
    if (t->id == id) {
        t = (T *)t->fn;
        r = ((s32 (*)(void *))t)(a);
        goto done;
    }
    i++;
    t++;
cond:
    if (i < n) goto body;
done:
    return r;
}
