#include "types.h"

u32 FileEntry_HashPath(char *path, u32 mask)
{
    s32 hash = *path++;
    goto cond;
body:
    hash = 37 * hash + *path++;
cond:
    if (*path != 0) goto body;
    return hash & (mask - 1);
}
