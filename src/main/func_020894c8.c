#include "types.h"

extern struct { u8 pad[4]; s16 f4; u16 f6; u8 f8; } data_0212ee1e;

s16 func_020894c8(void)
{
    return data_0212ee1e.f4;
}
