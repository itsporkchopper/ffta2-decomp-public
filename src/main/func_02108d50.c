#include "types.h"
typedef struct { u8 pad[0x1c0]; u8 b1c0; u8 b1c1; } O;
extern struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; void *f18; u8 b1c; } data_02132410;
extern void *func_020b1cfc(void *p, s32 size, void *fn, void *src);
extern void func_0210899c(void);
void func_02108d50(u32 a, u32 b)
{
    struct { u32 x; u32 a; u32 b; } s;
    s.a = a;
    s.b = b;
    data_02132410.f18 = func_020b1cfc((void *)(data_02132410.b1c = 0), 0x1c4, func_0210899c, &s);
}
