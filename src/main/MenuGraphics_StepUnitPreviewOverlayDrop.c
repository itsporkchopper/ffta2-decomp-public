#include "menu_graphics_unit_preview.h"
#pragma opt_strength_reduction off
s32 MenuGraphics_StepUnitPreviewOverlayDrop(void) {
    s32 allOverlaysLanded = 1;
    s32 i;
    i = 0;
    goto cond;
body:
    {
        MenuGraphicsUnitPreviewState *previewState = &gMenuGraphicsFirstUnitPreviewState[i];
        if (previewState->state == 6) {
            previewState->overlayYFx12 += 0x3000;
            if (previewState->overlayYFx12 < 0x4a000) {
                allOverlaysLanded = 0;
            } else {
                previewState->overlayYFx12 = 0x4a000;
            }
        }
    }
    i++;
cond:
    if (i < MENU_GRAPHICS_UNIT_PREVIEW_COUNT) goto body;
    return allOverlaysLanded;
}
