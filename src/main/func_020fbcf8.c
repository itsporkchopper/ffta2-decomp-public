#include "types.h"
extern void *func_020fadf0(void *);
extern void *func_020fadf8(void *);
extern u32 *func_020fad98(void *);
void func_020fbcf8(void *o)
{
    void *p = func_020fadf0(o);
    goto cond;
body:
    *func_020fad98(p) |= 0x20000;
    p = func_020fadf8(p);
cond:
    if (p != 0) goto body;
}
