#include "types.h"

extern void GXi_NopClearFifo128_(u32);

void G3X_ClearFifo(void)
{
    GXi_NopClearFifo128_(0x4000400);
    while (*(vu32 *)0x4000600 & 0x8000000) {
    }
}
