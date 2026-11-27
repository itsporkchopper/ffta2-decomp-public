#include "types.h"

extern s32 *gMapResourceSectionTags[];

s32 Map_FindResourceSectionType(s32 *p)
{
    s32 i = 0;
    goto cond;
body:
    if (*(volatile s32 *)p == *gMapResourceSectionTags[i]) return i;
    i++;
cond:
    if (i < 7) goto body;
    return -1;
}
