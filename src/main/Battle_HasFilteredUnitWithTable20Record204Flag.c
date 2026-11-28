#include "types.h"

typedef struct { void *p; } A;

extern s32 Unit_TestFlag(void *, s32);
extern s32 UnitList_CollectUnits(s32, s32, void *, s32);
extern s32 Unit_HaveDifferentUnitFlagsBit0(void *, s32);
extern void *Unit_GetProperty(s32, s32);
extern s32 BitArray_Test(void *, s32);
extern s32 SystemData_TestTable20Record204EvenBit(s32);

s32 Battle_HasFilteredUnitWithTable20Record204Flag(A *a)
{
    s32 buf[12];
    s32 n, i, j, f;
    void *e;
    if (Unit_TestFlag(a->p, 0x1d) != 0) return 0;
    if (Unit_TestFlag(a->p, 0xa) != 0) return 0;
    f = Unit_TestFlag(a->p, 0x1e);
    n = UnitList_CollectUnits(5, 0, buf, 0xc);
    i = 0;
    goto icond;
ibody:
    if (f != 0) {
        if (Unit_HaveDifferentUnitFlagsBit0(a->p, buf[i]) == 0) goto next;
    } else {
        if (Unit_HaveDifferentUnitFlagsBit0(a->p, buf[i]) != 0) goto next;
    }
    e = Unit_GetProperty(buf[i], 0x27);
    j = 0;
    goto jcond;
jbody:
    if (BitArray_Test(e, j) != 0) {
        if (SystemData_TestTable20Record204EvenBit(j) != 0) return 1;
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
