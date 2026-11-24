#include "types.h"
typedef struct { u32 a, b, c, d, e, f, g, h, i; } G;
extern G data_02129960;
extern u8 data_02129984[];
extern s32 func_02030e0c(void);
extern void func_0204a7dc(u8 *p);
extern void func_0204a874(u32 a);
extern void MTX_Identity22_(u8 *p);
BOOL func_0204a758(u8 *p)
{
    if (func_02030e0c() == 0) return 0;
    func_0204a7dc(p);
    data_02129960.f = 0;
    data_02129960.e = 0;
    data_02129960.d = 0;
    func_0204a874(1);
    data_02129960.c = *(u32 *)(p + 0x10);
    MTX_Identity22_(data_02129984);
    return 1;
}
