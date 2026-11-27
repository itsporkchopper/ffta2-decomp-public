#include "types.h"
typedef struct { s32 f0; u8 pad[0x1c]; s32 f20; u8 pad2[4]; } Ent;
extern Ent gMenuGraphicsFirstUnitPreviewState[];
#pragma opt_strength_reduction off
s32 MenuGraphics_StepUnitPreviewOverlayDrop(void) {
    s32 r = 1;
    s32 i;
    i = 0;
    goto cond;
body:
    {
        Ent *e = &gMenuGraphicsFirstUnitPreviewState[i];
        if (e->f0 == 6) {
            e->f20 += 0x3000;
            if (e->f20 < 0x4a000) {
                r = 0;
            } else {
                e->f20 = 0x4a000;
            }
        }
    }
    i++;
cond:
    if (i < 6) goto body;
    return r;
}
