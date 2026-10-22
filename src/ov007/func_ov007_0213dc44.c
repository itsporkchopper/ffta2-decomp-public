#include "types.h"
typedef struct { u16 a; } A;
typedef struct { u32 x; A *p; u32 y; } B;
extern void func_ov007_0213d3dc(void);
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_020b1cfc(u32 a, u32 b, void *c, void *d);
void func_ov007_0213dc44(u16 a)
{
    A s;
    B t;
    func_02009594(&s, 0, 2);
    s.a = a;
    t.p = &s;
    func_020b1cfc(0, 0x8c, func_ov007_0213d3dc, &t);
}
