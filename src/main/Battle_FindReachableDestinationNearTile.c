#include "types.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off

typedef struct { u16 tbl[0x400]; u16 cnt; } S;
typedef struct { u8 p0[8]; u8 b8; u8 b9; u8 pad[0x1a - 0xa]; u8 pad2[0x24 - 0x1a]; u8 b24; u8 b25; u8 pad3[0x74 - 0x26]; s32 f74; u8 pad4[8]; S s[1]; } A;

extern void Array_SortRecordsWithWorkspace(void *, void *, s32, s32, void *);
extern void Array_GetSortedGridCoordinates(void *, s32, u8 *, u8 *);
extern s32 Battle_FindUnitReachableDestinationTowardTile(void *, s32, s32, u8 *, u8 *);
extern s32 Array_CompareGridIndicesByManhattanDistance();

s32 Battle_FindReachableDestinationNearTile(A *a, u8 b, u8 c, u32 *d, u32 *e)
{
    S *s;
    s32 x, y, k;
    u8 buf[0x64];
    u8 o[4];
    a->b24 = b;
    a->b25 = c;
    s = &a->s[a->f74];
    s->cnt = a->b8 * a->b9;
    y = 0;
    goto ycond;
ybody:
    x = 0;
    goto xcond;
xbody:
    s->tbl[s->cnt++] = a->b8 * (u8)y + (u8)x;
    x++;
xcond:
    if (x < a->b8) goto xbody;
    y++;
ycond:
    if (y < a->b9) goto ybody;
    Array_SortRecordsWithWorkspace(buf, s, 2, s->cnt, Array_CompareGridIndicesByManhattanDistance);
    k = 0;
    goto kcond;
kbody:
    Array_GetSortedGridCoordinates(a, k, &o[1], &o[0]);
    if (Battle_FindUnitReachableDestinationTowardTile(a, o[1], o[0], &o[3], &o[2]) != 0) {
        *d = o[3];
        *e = o[2];
        return 1;
    }
    k++;
kcond:
    if (k < s->cnt) goto kbody;
    return 0;
}
