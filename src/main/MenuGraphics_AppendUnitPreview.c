#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_unit_transfer_slot.h"
#include "menu_graphics_shared_sub_resources.h"
#include "unit.h"

extern u32 Unit_GetProperty(u32, s32);
extern void MenuGraphics_QueueUnitResourceTransfers(MenuGraphicsUnitTransferSlot *);
extern u32 G2S_GetBG2ScrPtr(void);
extern void MI_CpuCopy8(void *, u32, s32);
extern void Unit_AppendIndexToSavedByteList(u32);
static inline BOOL t1(u32 unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
static inline BOOL t4(u32 unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0; }
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void MenuGraphics_AppendUnitPreview(u32 unit, s32 forceResourceTransfer) {
    u16 screenEntries[5][4];
    MenuGraphicsUnitTransferSlot transferRequest;
    s32 i;
    s32 rowIndex;
    s32 columnIndex;
    s32 tileIndex;
    if (t1(unit)) return;
    if (t4(unit)) return;
    i = 0;
    goto cond;
body:
    {
        MenuGraphicsUnitPreviewState *previewSlot = &gMenuGraphicsFirstUnitPreviewState[i];
        if (previewSlot->state != 0) goto next;
        previewSlot->unit = (Unit *)unit;
        if (i == 0 || forceResourceTransfer != 0) {
            transferRequest.unitKey = (void *)unit;
            transferRequest.imageTransferByteOffset = gMenuGraphicsSharedSubObjResource5LoadPrefix.textureOffset + 0x1680;
            transferRequest.paletteTransferByteOffset = gMenuGraphicsUnitStripObjPaletteResource.paletteOffset + 0xa0;
            MenuGraphics_QueueUnitResourceTransfers(&transferRequest);
            previewSlot->state = 2;
        } else {
            previewSlot->state = 1;
        }
        previewSlot->spriteYFx12 = 0;
        previewSlot->overlayYFx12 = 0;
        previewSlot->imageTransferByteOffset = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount * 0x280 + 0x20;
        tileIndex = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount * 20;
        i += 2;
        rowIndex = 0;
        goto rc;
    rb:
        columnIndex = 0;
        goto cc;
    cb:
        tileIndex++;
        screenEntries[rowIndex][columnIndex] = tileIndex | (i << 12);
        columnIndex++;
    cc:
        if (columnIndex < 4) goto cb;
        rowIndex++;
    rc:
        if (rowIndex < 5) goto rb;
        MI_CpuCopy8(screenEntries[0], G2S_GetBG2ScrPtr() + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount * 5 + 0x81) * 2, 8);
        MI_CpuCopy8(screenEntries[1], G2S_GetBG2ScrPtr() + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount * 5 + 0xa1) * 2, 8);
        MI_CpuCopy8(screenEntries[2], G2S_GetBG2ScrPtr() + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount * 5 + 0xc1) * 2, 8);
        MI_CpuCopy8(screenEntries[3], G2S_GetBG2ScrPtr() + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount * 5 + 0xe1) * 2, 8);
        MI_CpuCopy8(screenEntries[4], G2S_GetBG2ScrPtr() + (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount * 5 + 0x101) * 2, 8);
        Unit_AppendIndexToSavedByteList(unit);
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount++;
        return;
    }
next:
    i++;
cond:
    if (i < MENU_GRAPHICS_UNIT_PREVIEW_COUNT) goto body;
}
