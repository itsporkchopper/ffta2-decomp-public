#include "types.h"
typedef struct { s8 b[11]; } T;
extern T gMenuGraphicsUnitPreviewScrollOffsetTable;
typedef struct { u8 pad[0x76e]; u8 f76e; u8 f76f; } G;
extern G gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern struct { s32 w; u8 pad[0x24]; } gMenuGraphicsUnitPreviewArrayTailStorage[];
extern void Bg_SetSubScroll(s32, s32, s32);
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 MenuGraphics_StepUnitPreviewScroll(void) {
    T t = gMenuGraphicsUnitPreviewScrollOffsetTable;
    s32 cur;
    s32 prev;
    u8 idx;
    u8 nx;
    s32 i;
    idx = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76f;
    cur = t.b[idx];
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76e == 0) return 0;
    if (idx != 0) prev = t.b[idx - 1]; else prev = 0;
    nx = ++gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76f;
    if (nx < 10) {
        Bg_SetSubScroll(0, 0, cur);
        Bg_SetSubScroll(1, 0, cur);
        Bg_SetSubScroll(2, -4, cur);
        i = 0;
        goto c1;
    b1:
        gMenuGraphicsUnitPreviewArrayTailStorage[i].w = 0x4a000 - prev;
        i++;
    c1:
        if (i < ((volatile G *)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix)->f76e) goto b1;
        return 1;
    }
    Bg_SetSubScroll(0, 0, 0);
    Bg_SetSubScroll(1, 0, 0);
    Bg_SetSubScroll(2, -4, 0);
    i = 0;
    goto c2;
b2:
    gMenuGraphicsUnitPreviewArrayTailStorage[i].w = 0x4a000;
    i++;
c2:
    if (i < ((volatile G *)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix)->f76e) goto b2;
    return 0;
}
