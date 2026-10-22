#include "types.h"

extern void func_ov007_02136af8();
extern u32 func_020b1cfc(u32 a, u32 b, void *c, void *d);

typedef struct { u8 a; u8 b; } A;
typedef struct { u32 x; void *p; u32 y; } B;

u32 func_ov007_02136dbc(u8 a, u8 b)
{
    A s;
    B t;
    s.a = a;
    s.b = b;
    t.p = &s;
    return func_020b1cfc(0, 0x1cc, func_ov007_02136af8, &t);
}
