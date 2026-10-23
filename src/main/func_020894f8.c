#include "types.h"

extern struct { u8 pad[4]; s16 f4; u16 f6; u8 f8; } data_0212ee1e;

void func_020894f8(u8 v)
{
    data_0212ee1e.f8 = v;
}
