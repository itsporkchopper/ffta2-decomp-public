#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"
typedef struct { u32 v; u32 k; } B;
typedef struct { u32 self; u8 p[0x20]; u32 f24; u32 a[18]; s16 h70; } O;
extern u32 *Battle_GetUnitTable(void);
extern s32 Unit_PassesObserverHiddenStateFilter(u32 a, u32 b);
extern s32 Unit_GetProperty(u32 a, s32 b);
extern s32 UnitActor_IsVisibleByUnit(u32 a);
extern s32 func_020621f8(u32 a);
extern s32 func_02062228(u32 a, u32 b);
extern u32 Rand_NextU32(u32 a);
extern u32 _u32_div_f(u32 a, u32 b);
extern void Array_SortRecordsWithWorkspace(void *a, void *b, s32 c, s32 d, u32 e);
extern u32 gUnitListBattleUnitSortComparators[];
static inline BOOL chk(u32 p) { return (Unit_GetProperty(p, 8) & 0x20) != 0; }
s32 UnitList_BuildFilteredSortedBattleUnits(O *o, u32 fl, u32 mode)
{
    u32 f8;
    B buf[18];
    u32 f1;
    u8 tmp[0x68];
    u32 f2;
    u32 f4;
    u32 f40;
    s32 i;
    u32 p;
    s32 n;
    f2 = fl & 2;
    f8 = fl & 8;
    n = 0;
    f1 = fl & 1;
    i = n;
    f4 = fl & 4;
    f40 = fl & 0x40;
    goto c1;
b1:
    p = Battle_GetUnitTable()[i];
    if (p == 0) goto nx;
    if (Unit_PassesObserverHiddenStateFilter(o->self, p) == 0) goto nx;
    if (chk(p)) {
        if (f40 == 0) goto nx;
        if (UnitActor_IsVisibleByUnit(p) == 0) goto nx;
    }
    if (func_020621f8(p) != 0) {
        if (f4 == 0) goto nx;
    }
    if (func_02062228(p, o->self) != 0) {
        if (f2 == 0) goto nx;
    } else {
        if (f1 == 0) goto nx;
    }
    if (o->self == p && f8 == 0) goto nx;
    o->a[n] = p;
    n++;
nx:
    i++;
c1:
    if (i < 0x12) goto b1;
    if (n != 0) {
        if (mode == 3) o->f24 = 0;
        i = 0;
        goto c2;
    b2:
        switch (mode) {
        case 3:
            o->f24 += Unit_GetProperty(o->a[i], 0x1d);
            break;
        case 4:
            ((B *)&buf[0].k)[i].v = Rand_NextU32(0);
            break;
        }
        buf[i].v = o->a[i];
        i++;
    c2:
        if (i < n) goto b2;
        if (mode == 3) o->f24 = _u32_div_f(o->f24, n);
        Array_SortRecordsWithWorkspace(tmp, buf, 8, n, gUnitListBattleUnitSortComparators[mode]);
        i = 0;
        goto c3;
    b3:
        o->a[i] = buf[i].v;
        i++;
    c3:
        if (i < n) goto b3;
    }
    o->h70 = n;
    return n;
}
