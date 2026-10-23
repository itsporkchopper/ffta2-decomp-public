#include "types.h"

extern struct { u8 pad[0x20]; s32 f20; } data_02132634;

s32 func_02112374(void)
{
    return data_02132634.f20;
}
