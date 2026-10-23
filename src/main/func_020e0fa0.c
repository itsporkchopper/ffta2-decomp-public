#include "types.h"
typedef struct { u32 pad[2]; u32 f8; } G;
extern G data_02131644;
extern void func_020df578(void);
extern void func_020b1cfc(u32, u32, void (*)(void), void *);
void func_020e0fa0(u32 a, u32 b)
{
    struct { u32 z; u32 a; u32 b; } s;
    if (data_02131644.f8 != 0) return;
    if (b == 0) return;
    s.a = a;
    s.b = b;
    func_020b1cfc(0, 0x1d4, func_020df578, &s);
}
