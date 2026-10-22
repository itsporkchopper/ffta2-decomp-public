#include "types.h"

typedef struct { s32 f0 : 1; s32 f1 : 1; } Fl;
typedef struct { u32 a, b, c, d; Fl fl; } A;
typedef struct { u32 x; void *p; u32 y; } B;

extern void func_02009594(void *p, u32 v, u32 n);
extern u32 func_020b1cfc(u32 a, u32 b, void *c, void *d);
extern void func_ov007_0213fdc8();

u32 func_ov007_02140004(u32 a, u32 b, u32 c, u32 d, Fl *e)
{
    B t;
    A s;
    func_02009594(&s, 0, 0x14);
    s.a = a;
    s.b = b;
    s.c = c;
    s.d = d;
    if (e != 0) {
        s.fl.f0 = e->f0;
        s.fl.f1 = e->f1;
    }
    t.p = &s;
    return func_020b1cfc(0, 0xa4, func_ov007_0213fdc8, &t);
}
