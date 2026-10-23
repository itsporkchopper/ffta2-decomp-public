#include "types.h"
typedef struct { u8 pad[0x269c]; u32 f; } A;
extern void func_0203c1b8(u32 a);
extern u32 func_02042798(void);
extern void func_0203c1c8(u32 r, u32 a, u32 b, u32 c);
void func_02057c68(A *o, u32 a, u32 b, u32 c)
{
    u32 r;
    func_0203c1b8(a);
    r = func_02042798();
    func_0203c1c8(r, a, b, c);
    o->f = r;
}
