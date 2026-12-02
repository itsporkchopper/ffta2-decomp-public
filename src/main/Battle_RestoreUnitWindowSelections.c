#include "types.h"
typedef struct { u8 pad[0xc]; void (*yield)(s32); } UnitWindowTaskYieldView;
extern void Battle_EnableCursorHeightWindow(void);
extern void Battle_SetUnitWindowSelection(s32, s32, s32, u8 *);
extern s32 Battle_GetBusyUnitWindowCode(void);
extern void MapCursor_SetMode(s32);
void Battle_RestoreUnitWindowSelections(UnitWindowTaskYieldView *taskContext, s32 savedCursorMode, u32 savedWindowActivityMask, u8 *savedSelectionDescriptors, s32 firstWindowUnit, s32 secondWindowUnit, s32 requestUnitSelection)
{
    if (savedWindowActivityMask & 4) Battle_EnableCursorHeightWindow();
    if (savedWindowActivityMask & 1) Battle_SetUnitWindowSelection(firstWindowUnit, requestUnitSelection, 0, savedSelectionDescriptors);
    if (savedWindowActivityMask & 2) Battle_SetUnitWindowSelection(secondWindowUnit, requestUnitSelection, 1, savedSelectionDescriptors + 8);
    taskContext->yield(1);
    goto cond;
body:
    taskContext->yield(1);
cond:
    if (Battle_GetBusyUnitWindowCode() != 0) goto body;
    MapCursor_SetMode(savedCursorMode);
}
