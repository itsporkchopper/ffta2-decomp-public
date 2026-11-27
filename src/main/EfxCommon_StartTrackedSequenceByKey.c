#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_common_subs off

typedef struct {
    u32 w0;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
} E;

extern E gEfxTrackedSequenceEntries[4];
extern s32 Efx_IsSequenceSelectorSupported(u32, u32, u32);
extern u32 Efx_StartHandleSequence(u32, u32);

u32 EfxCommon_StartTrackedSequenceByKey(u32 a, u32 b)
{
    s32 i;
    E *e;
    u32 t;

    i = 0;
    goto cond;
body:
    e = &gEfxTrackedSequenceEntries[i];
    if (e->b6 == a) {
        t = e->b7 = b;
        if (Efx_IsSequenceSelectorSupported(0, e->w0, t) == 0) {
            return 0;
        }
        return Efx_StartHandleSequence(e->w0, e->b7);
    }
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
