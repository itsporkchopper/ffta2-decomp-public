#include "types.h"

extern struct { u8 pad[0x38]; s32 f38; } data_02132634;

void func_02112360(void)
{
    data_02132634.f38 = 1;
}
