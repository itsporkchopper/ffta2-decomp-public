#include "types.h"

extern u32 Unit_GetProperty(void *w, s32 k);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern void *Battle_CalculateUnitGrowthAverage(s32 k);
extern void *func_020f011c(void *p);
extern u32 func_020f0078(void *p, s32 k);
extern s32 func_020f1c18(u32 v, void *c);
extern u32 func_020f1cc8(s32 n, void *out, void *c);

static inline BOOL c1(void *w)
{
    return (Unit_GetProperty(w, 8) & 1) != 0;
}

static inline BOOL c4(void *w)
{
    return (Unit_GetProperty(w, 8) & 4) != 0;
}

u8 func_020b7818(void *w, s32 n, u16 *out, void *c)
{
    s32 ok = 1;
    u32 v;
    void *p;
    s32 k;
    u8 cnt;

    if (!c1(w)) {
        if (!c4(w)) {
            ok = 0;
        }
    }
    if (ok != 0) {
        p = func_020f011c(Battle_CalculateUnitGrowthAverage(0));
        cnt = 0;
        if (n <= 0) {
            return 0;
        }
        if (out != 0) {
            MI_CpuFill8(out, cnt, n * 2);
        }
        k = 0;
        goto cond;
    body:
        v = func_020f0078(p, k);
        if (cnt == n) goto done;
        if (func_020f1c18(v, c) != 0) {
            if (out != 0) {
                out[cnt] = v;
            }
            cnt = cnt + 1;
        }
        k++;
    cond:
        if (k < 4) goto body;
    done:
        return cnt;
    }
    return func_020f1cc8(n, out, c);
}
