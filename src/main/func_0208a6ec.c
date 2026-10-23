#include "types.h"

extern void func_02009650(void *, void *, s32);

#pragma opt_strength_reduction off
void func_0208a6ec(void *tmp, u8 *base, s32 size, s32 n, s32 (*cmp)(void *, void *))
{
    s32 i, j, off;
    i = 1;
    goto icond;
ibody:
    func_02009650(base + i * size, tmp, size);
    j = i - 1;
    goto jcond;
jbody:
    func_02009650(base + off, base + (j + 1) * size, size);
    j--;
jcond:
    if (j < 0) goto jend;
    off = j * size;
    if (cmp(tmp, base + off) < 0) goto jbody;
jend:
    func_02009650(tmp, base + (j + 1) * size, size);
    i++;
icond:
    if (i < n) goto ibody;
}
#pragma opt_strength_reduction reset
