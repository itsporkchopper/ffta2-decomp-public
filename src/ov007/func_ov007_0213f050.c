#include "types.h"
typedef struct Fl { u32 pad : 5; u32 f5 : 1; } Fl;
extern void func_020b274c(u8 *p, u32 v);
extern void func_020e0d94(u32 a, u32 v);

void func_ov007_0213f050(u8 *p, u32 v)
{
    ((Fl *)(p + 0x80))->f5 = (v == 0);
    func_020b274c(p, v ? 1 : 0);
    func_020e0d94(0x70, v ? 1 : 0);
}
