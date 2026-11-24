#include "types.h"

extern void MI_Copy36B(void *, vu32 *);

void G3_MultTransMtx33(void *a, u32 *b)
{
    vu32 *r = (vu32 *)0x4000400;
    *r = 0x19;
    MI_Copy36B(a, r);
    *(vu32 *)0x4000400 = b[0];
    *(vu32 *)0x4000400 = b[1];
    *(vu32 *)0x4000400 = b[2];
}
