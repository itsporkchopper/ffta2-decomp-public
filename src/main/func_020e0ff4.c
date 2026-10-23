#include "types.h"
typedef struct { u32 pad[2]; u32 f8; } G;
extern G data_02131644;
u32 func_020e0ff4(void)
{
    return data_02131644.f8 == 0;
}
