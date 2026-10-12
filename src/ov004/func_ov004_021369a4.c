#include "types.h"
extern const char *data_ov004_0213dec4[];
extern const char data_ov004_0213df00[];
extern const char data_ov004_0213df10[];
extern s32 func_0201d65c(void);
extern void func_02006be8(char *buf, const char *fmt, ...);
extern s32 func_0201fe38(char *buf);
extern s32 func_0201fea0(void);
extern s32 func_0201f134(s32 a, s32 b, s32 c, s32 d);
extern void func_0201ff60(s32 a, s32 b, s32 c);

static inline s32 iabs(s32 x) { if (x < 0) x = -x; return x; }

s32 func_ov004_021369a4(s32 id, s32 *out, s32 *sz)
{
    char buf[0x40];
    s32 n, h, neg, a;

    if ((u32)(id - 6) <= 1) {
        func_02006be8(buf, data_ov004_0213df00, func_0201d65c(), data_ov004_0213dec4[id]);
    } else {
        func_02006be8(buf, data_ov004_0213df10, data_ov004_0213dec4[id]);
    }
    *out = func_0201fe38(buf);
    n = func_0201fea0();
    if (n >= 0) neg = 1; else neg = 0;
    a = n;
    if (a < 0) a = -a;
    h = func_0201f134(6, a, 3, neg);
    if (n != 0) *sz = n;
    func_0201ff60(*out, h, n);
    return h;
}
