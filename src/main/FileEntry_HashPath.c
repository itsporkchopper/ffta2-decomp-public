#include "types.h"

u32 FileEntry_HashPath(char *s, u32 mask)
{
    s32 h = *s++;
    goto cond;
body:
    h = 37 * h + *s++;
cond:
    if (*s != 0) goto body;
    return h & (mask - 1);
}
