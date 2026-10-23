#include "types.h"
extern void func_020afb54(void *, u32, u32, u32);
typedef struct { u8 pad[0x10]; u8 f10; } A;
typedef struct { A *a; u8 pad[0x19]; u8 f1d; } C;
void func_020afac4(C *c)
{
    c->f1d = c->a->f10;
    func_020afb54(c, 0, 0, 0);
}
