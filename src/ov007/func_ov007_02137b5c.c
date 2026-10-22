#include "types.h"

extern void func_ov007_021378ac();
extern u32 func_020b1cfc(u32 a, u32 b, void *c, void *d);

typedef struct { u8 a; u8 b; u32 c; } A;
typedef struct { u32 x; void *p; u32 y; } B;

u32 func_ov007_02137b5c(u8 a, u8 b, u32 c)
{
    A s;
    B t;
    s.a = b;
    s.b = a;
    s.c = c;
    t.p = &s;
    return func_020b1cfc(0, 0x1dc, func_ov007_021378ac, &t);
}
