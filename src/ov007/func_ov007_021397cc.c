#include "types.h"

extern s32 func_020b1cfc(s32 a, s32 b, void *fn, void *c);
extern void func_ov007_02139584(void);

typedef struct { u32 x; void *p; u32 y; } T;

void func_ov007_021397cc(u8 a, u16 b, u32 c)
{
    T t;
    struct { u8 a; u16 b; u32 c; } args;
    args.c = c;
    args.a = a;
    args.b = b;
    t.p = &args;
    func_020b1cfc(0, 0x1cc, func_ov007_02139584, &t);
}
