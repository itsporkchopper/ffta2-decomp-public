#include "types.h"

extern struct { u8 pad[0x48]; s32 f48; } data_0212ee2c;

s32 func_0208a324(void)
{
    return data_0212ee2c.f48 == 0;
}
