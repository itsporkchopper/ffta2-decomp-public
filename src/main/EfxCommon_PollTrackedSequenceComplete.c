#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    u32 w0;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
} E;

extern E gEfxTrackedSequenceEntries[4];
extern s32 Efx_GetHandleStatus(u32);
extern s32 Efx_IsHandleSequenceActive(u32, u32);
extern u32 EfxCommon_TryReleaseTrackedSequenceByKey(u32);

u32 EfxCommon_PollTrackedSequenceComplete(u32 a)
{
    s32 i;
    E *e;

    i = 0;
    goto cond;
body:
    e = &gEfxTrackedSequenceEntries[i];
    if (e->b6 == a) {
        if (Efx_GetHandleStatus(e->w0) == 5) {
            EfxCommon_TryReleaseTrackedSequenceByKey(a);
            return 1;
        }
        return Efx_IsHandleSequenceActive(e->w0, e->b7) == 0;
    }
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
