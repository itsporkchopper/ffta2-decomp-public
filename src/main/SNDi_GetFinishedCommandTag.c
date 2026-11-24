#include "types.h"
extern struct { u32 a; u32 b; } *data_021208c0;
extern void DC_InvalidateRange(void *, u32);
u32 SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange(data_021208c0, 4);
    return data_021208c0->a;
}
