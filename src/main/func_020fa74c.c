#include "types.h"
typedef struct { u32 a; u8 b; u32 c; u32 d[3]; } S;
extern void func_02009594(void *, u32, u32);
extern void func_0204af24(u32, S *);
void func_020fa74c(u32 a, u32 b)
{
    S s;
    func_02009594(&s, 0, 0x18);
    s.a = 2;
    s.b = 0;
    s.c = a;
    func_0204af24(b, &s);
}
