#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u8 pad[0x2e0]; void *key; u8 pad2[0x2f4 - 0x2e4]; } B;
typedef struct { u8 e[0x90]; B b[0x18]; } G;
extern G *gMenuGraphicsUnitResourceState;
u32 MenuGraphics_FindUnitResourceBufferIndex(void *k)
{
    u8 i;
    if (k == 0) return 0;
    i = 0;
    goto cond;
body:
    if (gMenuGraphicsUnitResourceState->b[i].key == k) return i;
    i++;
cond:
    if (i < 0x18) goto body;
    return 0;
}
