#include "types.h"

extern void GX_SendFifo48B(void *);

void G3_MultMtx43(void *p)
{
    *(vu32 *)0x4000400 = 0x19;
    GX_SendFifo48B(p);
}
