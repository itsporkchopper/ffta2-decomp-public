#include "menu_graphics_unit_preview.h"
#pragma opt_strength_reduction off
void MenuGraphics_StepUnitPreviewDrop(void) {
    s32 i;
    i = 0;
    goto cond;
body:
    {
        MenuGraphicsUnitPreviewState *previewState = &gMenuGraphicsFirstUnitPreviewState[i];
        if (previewState->state == 2) {
            previewState->spriteYFx12 = previewState->spriteYFx12 + previewState->spriteYStepFx12;
            previewState->spriteYStepFx12 = previewState->spriteYStepFx12 + 0x4f2;
            if (previewState->spriteYFx12 < 0x4a000) return;
            previewState->spriteYFx12 = 0x4a000;
            previewState->state = 3;
            return;
        }
    }
    i++;
cond:
    if (i < MENU_GRAPHICS_UNIT_PREVIEW_COUNT) goto body;
}
