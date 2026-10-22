#include "types.h"
typedef struct { u8 a; u32 b; } A;
typedef struct { u32 x; A *p; u32 c; } B;
extern void func_ov007_021383fc(void);
extern void func_020b1cfc(u32 a, u32 b, void *c, void *d);
void func_ov007_0213d7bc(u8 a, u32 b, u32 c)
{
    A s;
    B t;
    s.a = a;
    s.b = b;
    t.p = &s;
    t.c = c;
    func_020b1cfc(0, 0xbc, func_ov007_021383fc, &t);
}
