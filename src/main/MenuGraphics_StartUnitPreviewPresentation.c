#include "types.h"
extern struct { u8 pad[0x76d]; u8 f76d; u8 pad2[0xf2]; u32 f860; u32 f0 : 1; u32 f1 : 1; u32 f2 : 1; u32 f3 : 1; u32 f4 : 1; u32 f5 : 1; u32 f6 : 1; u32 f7 : 1; u32 f8 : 1; } data_02130510;
extern void MenuGraphics_ClearUnitPreviewEntries(void);
extern u32 Task_Create(u32, void *, u32, u32);
extern void MenuGraphics_RunUnitPreviewPresentationTask(void);
extern void MenuGraphics_ClearStatusTextObject(void);
extern void MenuGraphics_ResetStatusTextCache(u32);
extern void MenuGraphics_QueueSubBg1TilePairUpdate(void);
extern void MenuGraphics_UpdateTwoDigitTileIndices(u32);
void MenuGraphics_StartUnitPreviewPresentation(void)
{
    data_02130510.f8 = 1;
    data_02130510.f76d = 1;
    MenuGraphics_ClearUnitPreviewEntries();
    data_02130510.f860 = Task_Create(3, MenuGraphics_RunUnitPreviewPresentationTask, 0x2000, 0xaf);
    data_02130510.f7 = 1;
    data_02130510.f1 = 0;
    MenuGraphics_ClearStatusTextObject();
    MenuGraphics_ResetStatusTextCache(0);
    data_02130510.f2 = 0;
    MenuGraphics_QueueSubBg1TilePairUpdate();
    MenuGraphics_UpdateTwoDigitTileIndices(1);
    data_02130510.f0 = 0;
    data_02130510.f3 = 0;
}
