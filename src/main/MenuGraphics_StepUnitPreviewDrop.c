#include "types.h"
typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; u8 pad[0x28 - 0x10]; } Ent;
extern Ent gMenuGraphicsFirstUnitPreviewState[];
#pragma opt_strength_reduction off
void MenuGraphics_StepUnitPreviewDrop(void) {
    s32 i;
    i = 0;
    goto cond;
body:
    {
        Ent *e = &gMenuGraphicsFirstUnitPreviewState[i];
        if (e->f0 == 2) {
            e->f8 = e->f8 + e->fc;
            e->fc = e->fc + 0x4f2;
            if (e->f8 < 0x4a000) return;
            e->f8 = 0x4a000;
            e->f0 = 3;
            return;
        }
    }
    i++;
cond:
    if (i < 6) goto body;
}
