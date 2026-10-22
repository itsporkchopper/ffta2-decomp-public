#include "types.h"

extern s32 func_020b1cfc(s32 a, s32 b, void *fn, void *c);
extern void func_ov007_0213921c(void);

typedef struct { u32 x; void *p; u32 y; } T;

void func_ov007_02139504(u8 a, u16 b)
{
    T t;
    struct { u8 a; u16 b; } args;
    args.a = a;
    args.b = b;
    t.p = &args;
    func_020b1cfc(0, 0x88, func_ov007_0213921c, &t);
}
