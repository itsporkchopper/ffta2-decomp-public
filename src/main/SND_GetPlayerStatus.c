#include "types.h"
extern struct { u32 a; u32 b; } *gSndSharedWork;
extern void DC_InvalidateRange(void *, u32);
u32 SND_GetPlayerStatus(void) {
    DC_InvalidateRange(&gSndSharedWork->b, 4);
    return gSndSharedWork->b;
}
