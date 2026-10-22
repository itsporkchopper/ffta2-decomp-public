#include "types.h"

extern struct { u32 pad[8]; u32 n; } data_0211e9a4;

u32 func_02006c34(void)
{
    return ++data_0211e9a4.n;
}
