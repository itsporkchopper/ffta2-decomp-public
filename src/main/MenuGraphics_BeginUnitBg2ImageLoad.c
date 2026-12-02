#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_unit_resource_io.h"
#include "unit.h"
extern u32 Unit_GetProperty(Unit *, s32);
extern u32 G2S_GetBG2ScrPtr(void);
extern void MI_CpuCopy8(void *, u32, s32);
static inline BOOL t1(Unit *unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void MenuGraphics_BeginUnitBg2ImageLoad(Unit *unit) {
    u16 screenEntries[5][4];
    s32 i;
    s32 row;
    s32 column;
    s32 tileNumber;
    if ((unit->flags & 0x100) == 0) return;
    if (t1(unit)) return;
    i = 0;
    goto cond;
body:
    {
        MenuGraphicsUnitPreviewState *previewState = &gMenuGraphicsFirstUnitPreviewState[i];
        if (previewState->state != 0) goto next;
        previewState->unit = unit;
        previewState->state = 3;
        previewState->readBuffer = MenuGraphics_BeginUnitResourceRead(previewState->unit, &previewState->fileEntry, &previewState->readByteCount, 0);
        previewState->overlayYFx12 = 0x4a000;
        previewState->imageTransferByteOffset = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount * 0x280 + 0x20;
        tileNumber = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount * 20;
        row = 0;
        goto rc;
    rb:
        column = 0;
        goto cc;
    cb:
        tileNumber++;
        screenEntries[row][column] = tileNumber | ((i + 2) << 12);
        column++;
    cc:
        if (column < 4) goto cb;
        row++;
    rc:
        if (row < 5) goto rb;
        MI_CpuCopy8(screenEntries[0], G2S_GetBG2ScrPtr() + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount * 5 + 0x81) * 2, 8);
        MI_CpuCopy8(screenEntries[1], G2S_GetBG2ScrPtr() + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount * 5 + 0xa1) * 2, 8);
        MI_CpuCopy8(screenEntries[2], G2S_GetBG2ScrPtr() + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount * 5 + 0xc1) * 2, 8);
        MI_CpuCopy8(screenEntries[3], G2S_GetBG2ScrPtr() + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount * 5 + 0xe1) * 2, 8);
        MI_CpuCopy8(screenEntries[4], G2S_GetBG2ScrPtr() + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount * 5 + 0x101) * 2, 8);
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount++;
        return;
    }
next:
    i++;
cond:
    if (i < MENU_GRAPHICS_UNIT_PREVIEW_COUNT) goto body;
}
