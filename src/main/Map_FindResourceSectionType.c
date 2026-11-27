#include "types.h"

extern s32 *data_0211cba8[];

s32 Map_FindResourceSectionType(s32 *p)
{
    s32 i = 0;
    goto cond;
body:
    if (*(volatile s32 *)p == *data_0211cba8[i]) return i;
    i++;
cond:
    if (i < 7) goto body;
    return -1;
}
