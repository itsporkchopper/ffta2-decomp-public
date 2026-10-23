#include "types.h"
typedef struct { u8 pad[0xfe]; u8 f:1; u8 skip:1; } O;
extern u32 data_0211db74;
extern void func_020835a4(u32, u32, u32, u32);
extern void func_0205e974(u32, u32);
void func_020d1cd4(O *o, u32 a, u32 b, u32 c, u32 d, u8 e)
{
    if (o->skip == 1) return;
    if (data_0211db74 != 0) func_020835a4(1, b, c, d);
    func_0205e974(a, e);
}
