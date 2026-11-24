#include "types.h"

extern u32 Unit_GetProperty(void *w, s32 k);
extern void *Battle_CalculateUnitGrowthAverage(s32 k);
extern void *func_020f011c(void *p);
extern u32 func_020f0078(void *p, s32 k);
extern u32 Rand_NextU32(s32 k);

static inline BOOL c1(void *w)
{
    return (Unit_GetProperty(w, 8) & 1) != 0;
}

static inline BOOL c4(void *w)
{
    return (Unit_GetProperty(w, 8) & 4) != 0;
}

u16 func_020b791c(void *w)
{
    s32 ok = 1;
    u16 buf[4];
    u16 *b;
    void *p;
    s32 k;

    if (!c1(w)) {
        if (!c4(w)) {
            ok = 0;
        }
    }
    if (ok == 0) {
        return 0;
    }
    p = func_020f011c(Battle_CalculateUnitGrowthAverage(0));
    k = 0;
    b = buf;
    goto cond;
body:
    b[k] = func_020f0078(p, k);
    k++;
cond:
    if (k < 4) goto body;
    return buf[Rand_NextU32(0) & 3];
}
