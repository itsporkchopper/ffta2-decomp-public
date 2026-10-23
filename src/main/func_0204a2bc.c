#include "types.h"
extern const char data_0211c2b8[], data_0211c2d0[], data_0211c2f4[], data_0211c318[];
extern void func_02006be8(char *d, const char *f, u32 a);
extern u32 func_0201d65c(void);
extern u32 func_0201fe38(const char *s);
extern void func_0201ffa4(u32 a, u32 b, u32 c);
extern void func_0201ffe8(u32 a);
void func_0204a2bc(u32 k, u32 x, u32 b, u32 c)
{
    char buf[64];
    u32 r;
    switch (k) {
    case 0:
        r = func_0201fe38(data_0211c2b8);
        break;
    case 4:
        func_02006be8(buf, data_0211c2d0, func_0201d65c());
        r = func_0201fe38(buf);
        break;
    case 6:
        func_02006be8(buf, data_0211c2f4, func_0201d65c());
        r = func_0201fe38(buf);
        break;
    case 8:
        break;
    case 7:
        r = func_0201fe38(data_0211c318);
        break;
    }
    func_0201ffa4(r, c, b);
    func_0201ffe8(r);
}
