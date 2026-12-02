#include "types.h"

extern void Array_InsertionSortRecordsWithWorkspace(void *, void *, s32, s32, s32 (*)(void *, void *));

#pragma opt_propagation off
#pragma opt_strength_reduction off
void Array_SortRecordsWithWorkspace(s32 *workspace, u8 *base, s32 recordSize, s32 recordCount, s32 (*compare)(void *, void *))
{
    s32 lo = 0;
    s32 hi;
    s32 stackDepth = 0;
    s32 *upperBounds = workspace + 12;
    s32 i, j, k, pivotOffset, upperSpan, lowerSpan;
    u8 *pa, *pb;

    hi = recordCount - 1;
loop:
    if (hi - lo <= 10) {
        if (stackDepth == 0) goto done;
        stackDepth--;
        lo = workspace[stackDepth];
        hi = upperBounds[stackDepth];
    }
    i = lo;
    pivotOffset = recordSize * ((lo + hi) / 2);
    j = hi;
    goto first;
fbody:
    i++;
first:
    pa = base + i * recordSize;
    if (compare(pa, base + pivotOffset) < 0) goto fbody;
    goto second;
sbody:
    j--;
second:
    pb = base + j * recordSize;
    if (compare(base + pivotOffset, pb) < 0) goto sbody;
    if (i >= j) goto part;
    k = recordSize;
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
    upperSpan = hi - j;
    lowerSpan = i - lo;
    if (lowerSpan > upperSpan) {
        if (lowerSpan > 10) {
            workspace[stackDepth] = lo;
            upperBounds[stackDepth] = i - 1;
            stackDepth++;
        }
        lo = j + 1;
    } else {
        if (upperSpan > 10) {
            workspace[stackDepth] = j + 1;
            upperBounds[stackDepth] = hi;
            stackDepth++;
        }
        hi = i - 1;
    }
    goto loop;
done:
    Array_InsertionSortRecordsWithWorkspace(workspace + 24, base, recordSize, recordCount, compare);
}
#pragma opt_strength_reduction reset
#pragma opt_propagation reset
