#pragma opt_lifetimes off
#include "types.h"

extern s32 func_020b4e18(void *o, s32 n);
extern u8 *func_020bca94(void);
extern void *func_020b5278(void *p, s32 n);
extern s32 _s32_div_f(s32 a, s32 b);

static inline BOOL z6(void *o) { return func_020b4e18(o, 6) == 0; }
static inline BOOL t1(void *o) { return (func_020b4e18(o, 8) & 1) != 0; }
static inline BOOL t4(void *o) { return (func_020b4e18(o, 8) & 4) != 0; }
static inline BOOL t20(void *o) { return (func_020b4e18(o, 8) & 0x20) != 0; }

u8 func_020b8dcc(void)
{
    u8 *p;
    void *e;
    s32 i;
    s32 sum;
    s32 cnt;
    s32 s9;
    s32 s10;

    p = func_020bca94();
    sum = 0;
    cnt = 0;
    i = 0;

    goto cond;
body:

        e = func_020b5278(p, 0x4a);
        if (!z6(e)) {
            s9 = 0;
            s10 = 0;
            if (!t1(e)) {
                if (!t4(e)) {
                    s10 = 1;
                }
            }
            if (s10 != 0) {
                if (!t20(e)) {
                    s9 = 1;
                }
            }
            if (s9 != 0) {
                sum += func_020b4e18(e, 0xe);
                cnt++;
            }
        }
    
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
    if (cnt == 0) {
        sum = 1;
    } else {
        sum = _s32_div_f(sum, cnt);
    }
    if (sum > 99) {
        sum = 99;
    }
    return sum;
}
