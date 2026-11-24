#include "types.h"
typedef struct { u32 a; u8 b; u32 c; u32 d[3]; } S;
extern void MI_CpuFill8(void *, u32, u32);
extern void func_0204af24(u32, S *);
void func_020fa74c(u32 a, u32 b)
{
    S s;
    MI_CpuFill8(&s, 0, 0x18);
    s.a = 2;
    s.b = 0;
    s.c = a;
    func_0204af24(b, &s);
}
