#include "types.h"

extern struct { u8 pad[4]; s16 f4; u16 f6; u8 f8; } data_0212ee1e;

u8 func_02089508(void)
{
    return data_0212ee1e.f8;
}
