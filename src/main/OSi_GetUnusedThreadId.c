#include "types.h"

extern struct { u32 pad[8]; u32 n; } data_0211e9a4;

u32 OSi_GetUnusedThreadId(void)
{
    return ++data_0211e9a4.n;
}
