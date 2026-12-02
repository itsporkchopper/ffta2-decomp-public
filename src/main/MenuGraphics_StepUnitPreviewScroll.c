#include "menu_graphics_unit_strip_storage.h"
typedef struct { s8 scrollOffsets[11]; } MenuGraphicsPreviewScrollOffsetTable;
extern MenuGraphicsPreviewScrollOffsetTable gMenuGraphicsUnitPreviewScrollOffsetTable;
extern void Bg_SetSubScroll(s32, s32, s32);
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 MenuGraphics_StepUnitPreviewScroll(void) {
    MenuGraphicsPreviewScrollOffsetTable scrollOffsetTable = gMenuGraphicsUnitPreviewScrollOffsetTable;
    s32 currentScrollY;
    s32 previousScrollY;
    u8 stepIndex;
    u8 nextStepIndex;
    s32 i;
    stepIndex = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewScrollStepIndex;
    currentScrollY = scrollOffsetTable.scrollOffsets[stepIndex];
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount == 0) return 0;
    if (stepIndex != 0) previousScrollY = scrollOffsetTable.scrollOffsets[stepIndex - 1]; else previousScrollY = 0;
    nextStepIndex = ++gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewScrollStepIndex;
    if (nextStepIndex < 10) {
        Bg_SetSubScroll(0, 0, currentScrollY);
        Bg_SetSubScroll(1, 0, currentScrollY);
        Bg_SetSubScroll(2, -4, currentScrollY);
        i = 0;
        goto c1;
    b1:
        gMenuGraphicsFirstUnitPreviewState[i].overlayYFx12 = 0x4a000 - previousScrollY;
        i++;
    c1:
        if (i < ((volatile MenuGraphicsUnitStripStorage *)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix)->collected.counts.previewCount) goto b1;
        return 1;
    }
    Bg_SetSubScroll(0, 0, 0);
    Bg_SetSubScroll(1, 0, 0);
    Bg_SetSubScroll(2, -4, 0);
    i = 0;
    goto c2;
b2:
    gMenuGraphicsFirstUnitPreviewState[i].overlayYFx12 = 0x4a000;
    i++;
c2:
    if (i < ((volatile MenuGraphicsUnitStripStorage *)&gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix)->collected.counts.previewCount) goto b2;
    return 0;
}
