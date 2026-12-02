#include "types.h"

extern void GX_SendFifo48B(void *);

void G3_LoadMtx43(void *viewMatrix)
{
    *(vu32 *)0x4000400 = 0x17;
    GX_SendFifo48B(viewMatrix);
}
