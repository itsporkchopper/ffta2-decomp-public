#include "types.h"

typedef struct { void *p; } A;

extern s32 func_020635d0(void *, s32);
extern s32 func_020bb9e0(s32, s32, void *, s32);
extern s32 func_02062228(void *, s32);
extern void *func_020b4e18(s32, s32);
extern s32 func_0208a674(void *, s32);
extern s32 func_02048e20(s32);

s32 func_020ca144(A *a)
{
    s32 buf[12];
    s32 n, i, j, f;
    void *e;
    if (func_020635d0(a->p, 0x1d) != 0) return 0;
    if (func_020635d0(a->p, 0xa) != 0) return 0;
    f = func_020635d0(a->p, 0x1e);
    n = func_020bb9e0(5, 0, buf, 0xc);
    i = 0;
    goto icond;
ibody:
    if (f != 0) {
        if (func_02062228(a->p, buf[i]) == 0) goto next;
    } else {
        if (func_02062228(a->p, buf[i]) != 0) goto next;
    }
    e = func_020b4e18(buf[i], 0x27);
    j = 0;
    goto jcond;
jbody:
    if (func_0208a674(e, j) != 0) {
        if (func_02048e20(j) != 0) return 1;
    }
    j++;
jcond:
    if (j < 0x49) goto jbody;
next:
    i++;
icond:
    if (i < n) goto ibody;
    return 0;
}
