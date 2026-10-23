#include "types.h"
typedef struct { u32 id; s32 (*fn)(void); } T;
s32 func_0203c094(u32 a, u32 id, T *t, s32 n)
{
    s32 r = -1;
    s32 i = 0;
    goto cond;
body:
    if (t->id == id) {
        r = t->fn();
        goto done;
    }
    i++;
    t++;
cond:
    if (i < n) goto body;
done:
    return r;
}
