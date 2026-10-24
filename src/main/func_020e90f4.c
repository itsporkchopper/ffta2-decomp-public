#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
typedef struct N {
    u8 pad[0x21];
    u8 f;
    s16 h22;
    u8 pad2[8];
    struct N *next;
} N;
extern u32 func_02011d18(u32 a);
extern void func_02006be8(char *buf, const char *fmt, u32 v);
extern s32 func_02013fbc(char *buf);
extern const char data_0211e2d0[];
extern N *func_020e8d64(u32 a, u32 b);
s32 func_020e90f4(u32 a, u32 b, u32 c, u32 fl)
{
    char buf[0x20];
    s32 len, i, n;
    N *p;
    func_02006be8(buf, data_0211e2d0, func_02011d18(c));
    len = func_02013fbc(buf);
    p = func_020e8d64(a, b);
    n = 0;
    i = 0;
    goto cond;
body:
    p->f &= ~3;
    if (i < len) {
        p->h22 = buf[len - i - 1] - 0x30;
        n++;
        p->f |= 1;
    } else {
        p->h22 = 0;
        if (fl & 2) {
            n++;
            p->f |= 3;
        } else if (fl & 1) {
            n++;
            p->f |= 1;
        }
    }
    p = p->next;
    i++;
cond:
    if (p != 0) goto body;
    return n;
}
