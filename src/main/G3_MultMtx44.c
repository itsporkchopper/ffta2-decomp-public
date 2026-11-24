#include "types.h"

extern void GX_SendFifo64B(void *);

void G3_MultMtx44(void *p)
{
    *(vu32 *)0x4000400 = 0x18;
    GX_SendFifo64B(p);
}
