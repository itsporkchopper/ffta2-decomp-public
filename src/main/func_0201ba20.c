#include "types.h"
typedef struct Ch { u8 pad[0x2c]; u8 f2c; u8 pad2[0xf]; u8 f3c; } Ch;
extern void func_02009acc(u32 a, s32 b);
extern void func_02009a64(u32 a);
extern void func_0201bac0(Ch *c);
void func_0201ba20(Ch *c)
{
    if (c->f2c == 2) {
        func_02009acc(c->f3c, -0x2d3);
    }
    func_02009a64(c->f3c);
    func_0201bac0(c);
}
