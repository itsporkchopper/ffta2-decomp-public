#include "types.h"

extern const u8 data_0211e894[];

u32 JobLabel_GetAtlasIndex(u32 v)
{
    u32 i;
    i = 0;
    goto c;
b:
    if (data_0211e894[i] == v) return i;
    i++;
    i = (u8)i;
c:
    if (data_0211e894[i] != 0) goto b;
    return 0;
}
