#include "types.h"

extern void func_02048978(u32 a, u32 b, u32 c, u32 d);
extern void func_02009650(u32 a, u32 b, u32 c);

typedef struct {
    u8 pad[0xd8];
    u16 d8;
    u8 pad2[0xe4 - 0xda];
    u32 e4;
    u32 e8;
    u16 ec;
} O;

void func_0205deb0(O *o)
{
    u32 t = (u32)(o->ec << 15) >> 16;
    if (o->d8 == 1) {
        func_02048978(o->e4, o->e8, 0x1f, t);
        return;
    }
    func_02009650(o->e8, o->e4, o->ec);
}
