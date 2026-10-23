#include "types.h"
typedef struct { u8 pad[0xc91c]; u32 f91c; } G;
extern G *func_020672ec(void);
extern void func_0207270c(u32);
void func_0206d530(void)
{
    if (func_020672ec() == 0) return;
    if (func_020672ec()->f91c == 0) return;
    func_0207270c(func_020672ec()->f91c);
    func_020672ec()->f91c = 0;
}
