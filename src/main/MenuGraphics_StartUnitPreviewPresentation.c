#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_task_yield_context.h"
extern void MenuGraphics_ClearUnitPreviewEntries(void);
extern void MenuGraphics_ClearStatusTextObject(void);
extern void MenuGraphics_ResetStatusTextCache(u32);
extern void MenuGraphics_QueueSubBg1TilePairUpdate(void);
extern void MenuGraphics_UpdateTwoDigitTileIndices(u32);
void MenuGraphics_StartUnitPreviewPresentation(void)
{
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.unitPreviewPresentationActive = 1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.archiveVariant = 1;
    MenuGraphics_ClearUnitPreviewEntries();
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.previewTaskHandle = Task_Create(3, (u32)MenuGraphics_RunUnitPreviewPresentationTask, 0x2000, 0xaf);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.bit7 = 1;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.statusDisplayEnabled = 0;
    MenuGraphics_ClearStatusTextObject();
    MenuGraphics_ResetStatusTextCache(0);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.unitDetailsEnabled = 0;
    MenuGraphics_QueueSubBg1TilePairUpdate();
    MenuGraphics_UpdateTwoDigitTileIndices(1);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.orderDigitsEnabled = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.scrollIndicatorsEnabled = 0;
}
