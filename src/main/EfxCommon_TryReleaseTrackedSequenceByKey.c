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
extern void Efx_RequestHandleRelease(u32);
extern void MI_CpuFill8(void *, u32, u32);

u32 EfxCommon_TryReleaseTrackedSequenceByKey(u32 a)
{
    s32 i;
    E *e;
    s32 r;

    i = 0;
    goto cond;
body:
    e = &gEfxTrackedSequenceEntries[i];
    if (e->b6 == a) {
        r = Efx_GetHandleStatus(e->w0);
        if (r != 0 && r != 3 && r != 5) {
            return 0;
        }
        if (r != 0) {
            Efx_RequestHandleRelease(e->w0);
        }
        MI_CpuFill8(e, 0, 8);
        return 1;
    }
    i++;
cond:
    if (i < 4) goto body;
    return 1;
}
