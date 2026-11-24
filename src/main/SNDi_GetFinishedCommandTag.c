#include "types.h"
extern struct { u32 a; u32 b; } *gSndSharedWork;
extern void DC_InvalidateRange(void *, u32);
u32 SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange(gSndSharedWork, 4);
    return gSndSharedWork->a;
}
