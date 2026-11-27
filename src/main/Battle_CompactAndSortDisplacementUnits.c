#include "types.h"

typedef struct Ent {
    s32 id;
    s32 key;
} Ent;

extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 abs(s32);
extern void MATH_QSort(void *, s32, s32, void *, s32);
extern s32 Battle_CompareDisplacementSortKeys(void *, void *);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
s32 Battle_CompactAndSortDisplacementUnits(s32 *arr, s32 n, s32 id, s32 mode)
{
    u32 x0 = (u8)(s8)Unit_GetBattleSlotProperty(id, 0x2e);
    u32 y0 = (u8)(s8)Unit_GetBattleSlotProperty(id, 0x2f);
    s32 i;
    s32 j;
    s32 m;
    Ent ent[12];
    i = 0;
    goto c1;
b1:
    if (arr[i] != 0) {
        j = 0;
        goto c2;
    b2:
        if (arr[j] != 0 && i != j) {
            if (arr[i] == arr[j]) arr[j] = 0;
        }
        j++;
    c2:
        if (j < n) goto b2;
    }
    i++;
c1:
    if (i < n) goto b1;
    m = 0;
    i = 0;
    goto c3;
b3:
    if (arr[i] != 0) {
        u32 ex, ey;
        ent[m].id = arr[i];
        ex = (u8)(s8)Unit_GetBattleSlotProperty(arr[i], 0x2e);
        ey = (u8)(s8)Unit_GetBattleSlotProperty(arr[i], 0x2f);
        switch (mode) {
        case 0:
        case 2: {
            s32 a = abs(ey - y0);
            s32 b = abs(x0 - 1 - ex);
            ent[m].key = b + (a << 8);
            break;
        }
        case 1:
        case 3: {
            s32 a = abs(ex - x0);
            s32 b = abs(-1);
            ent[m].key = b + (a << 8);
            break;
        }
        }
        m++;
    }
    i++;
c3:
    if (i < n) goto b3;
    MATH_QSort(ent, m, 8, Battle_CompareDisplacementSortKeys, 0);
    i = 0;
    goto c4;
b4:
    arr[i] = ent[i].id;
    i++;
c4:
    if (i < m) goto b4;
    return m;
}
