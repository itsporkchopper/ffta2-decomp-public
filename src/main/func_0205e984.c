#include "types.h"

typedef struct {
    u8 pad[0x60];
    u16 f60;
    u8 pad2[0xf4 - 0x62];
    u8 f4;
} O;

void func_0205e984(O *o, u32 v)
{
    if (!(o->f4 & 8)) {
        o->f60 = v;
    }
}
