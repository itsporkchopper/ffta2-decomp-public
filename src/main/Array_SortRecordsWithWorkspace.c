#include "types.h"

extern void func_0208a6ec(void *, void *, s32, s32, s32 (*)(void *, void *));

#pragma opt_propagation off
#pragma opt_strength_reduction off
void Array_SortRecordsWithWorkspace(s32 *stk, u8 *base, s32 size, s32 n, s32 (*cmp)(void *, void *))
{
    s32 lo = 0;
    s32 hi;
    s32 top = 0;
    s32 *his = stk + 12;
    s32 i, j, k, p, a, b;
    u8 *pa, *pb;

    hi = n - 1;
loop:
    if (hi - lo <= 10) {
        if (top == 0) goto done;
        top--;
        lo = stk[top];
        hi = his[top];
    }
    i = lo;
    p = size * ((lo + hi) / 2);
    j = hi;
    goto first;
fbody:
    i++;
first:
    pa = base + i * size;
    if (cmp(pa, base + p) < 0) goto fbody;
    goto second;
sbody:
    j--;
second:
    pb = base + j * size;
    if (cmp(base + p, pb) < 0) goto sbody;
    if (i >= j) goto part;
    k = size;
    goto sc;
sb:
    {
        u8 t = *pa;
        *pa++ = *pb;
        *pb++ = t;
    }
sc:
    if (k-- != 0) goto sb;
    i++;
    j--;
    goto first;
part:
    a = hi - j;
    b = i - lo;
    if (b > a) {
        if (b > 10) {
            stk[top] = lo;
            his[top] = i - 1;
            top++;
        }
        lo = j + 1;
    } else {
        if (a > 10) {
            stk[top] = j + 1;
            his[top] = hi;
            top++;
        }
        hi = i - 1;
    }
    goto loop;
done:
    func_0208a6ec(stk + 24, base, size, n, cmp);
}
#pragma opt_strength_reduction reset
#pragma opt_propagation reset
