#include "types.h"
typedef struct { void *s; u8 p4, f5, f6, p7; u16 f8, fa; } H;
typedef struct { u8 p0[0xf0]; u32 ff0; } G;
extern G *data_0212eea8;
extern H *func_0208c3f0();
extern void func_0208c50c();
BOOL func_02090780(s32 a)
{
    H *h = func_0208c3f0(a);
    if (h == 0) return 0;
    func_0208c50c(h, h->f5, data_0212eea8->ff0);
    h->f8 = 0;
    h->fa = 0;
    return 1;
}
