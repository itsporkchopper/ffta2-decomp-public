#include "types.h"

extern void MI_CpuCopy8(void *, void *, s32);

#pragma opt_strength_reduction off
void Array_InsertionSortRecordsWithWorkspace(void *tmp, u8 *base, s32 size, s32 n, s32 (*cmp)(void *, void *))
{
    s32 i, j, off;
    i = 1;
    goto icond;
ibody:
    MI_CpuCopy8(base + i * size, tmp, size);
    j = i - 1;
    goto jcond;
jbody:
    MI_CpuCopy8(base + off, base + (j + 1) * size, size);
    j--;
jcond:
    if (j < 0) goto jend;
    off = j * size;
    if (cmp(tmp, base + off) < 0) goto jbody;
jend:
    MI_CpuCopy8(tmp, base + (j + 1) * size, size);
    i++;
icond:
    if (i < n) goto ibody;
}
#pragma opt_strength_reduction reset
