#include "types.h"
extern u16 *Battle_GetAiTargetTileIndexList(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Array_SortRecordsWithWorkspace(void *a, void *b, s32 c, s32 d, u32 e);
extern u32 gArrayGridIndexSortComparators[];
u32 Array_SortGridIndicesByMode(u8 *o, u32 k, u32 nn)
{
    u32 n = nn;
    u8 tmp[0x64];
    u16 *t = Battle_GetAiTargetTileIndexList();
    u32 i;
    if (n == 0) {
        n = t[0x400];
    } else {
        n = (u16)(o[8] * o[9]);
        MI_CpuFill8(t, 0xff, 0x800);
        i = 0;
        goto c;
    b:
        t[i] = i;
        i = (u16)(i + 1);
    c:
        if (i < n) goto b;
        t[0x400] = n;
    }
    if (k != 8 && k != 9) goto sk;
    o[0x24] = o[4];
    o[0x25] = o[5];
sk:
    Array_SortRecordsWithWorkspace(tmp, t, 2, n, gArrayGridIndexSortComparators[k]);
    return n;
}
