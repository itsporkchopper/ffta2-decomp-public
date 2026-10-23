#include "types.h"
typedef struct { u32 a, b; } H;
extern const char data_0211e71c[];
typedef struct { u32 f0, f4, f8, fc; } G;
extern G data_02131cf0;
extern u32 func_0201d65c(void);
extern void func_02006be8(char *buf, const char *fmt, u32 n);
extern u32 func_0201fce4(u32 a, char *buf, u32 b, u32 c);
extern u32 func_0201fea0(void);
extern void func_0201ffe8(u32 h);
extern u32 func_02030214(u32 a, u32 b);
extern void func_0201ff60(u32 a, u32 b, u32 c);
s32 func_02101bc0(H *h, u32 b, u32 c)
{
    char buf[0x40];
    u32 r;
    func_02006be8(buf, data_0211e71c, func_0201d65c());
    h->a = func_0201fce4(data_02131cf0.f0, buf, b, 1);
    r = func_0201fea0();
    if (r == 0) {
        func_0201ffe8(h->a);
        h->a = 0;
        return 0;
    }
    h->b = func_02030214(r, c);
    func_0201ff60(h->a, h->b, r);
    return 1;
}
