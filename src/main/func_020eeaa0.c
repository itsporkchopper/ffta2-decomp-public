#include "types.h"
extern void *func_020ee9d4();
extern void *func_020ee9e4(void *);
extern BOOL func_020eea1c(void *);
void *func_020eeaa0(void *a, u32 b)
{
    void *p = func_020ee9d4(a, b);
    goto cond;
body:
    if (func_020eea1c(p) != 0) return p;
    p = func_020ee9e4(p);
cond:
    if (p != 0) goto body;
    return 0;
}
