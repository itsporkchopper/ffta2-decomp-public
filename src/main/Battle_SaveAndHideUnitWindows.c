#include "types.h"
typedef struct { u8 pad[0xc]; void (*yield)(s32); } UnitWindowTaskYieldView;
extern void UiTextPanel_HideGroup(s32);
extern u8 MapCursor_GetMode(void);
extern void MapCursor_SetMode(s32);
extern s32 Battle_GetBusyUnitWindowCode(void);
extern u8 UiWindow_GetSharedWindowActivityMask(void);
extern void Battle_CopyUnitWindowSelectionDescriptor(u8 *, s32);
extern s32 Battle_GetUnitWindowSelectedUnit(s32);
extern void Battle_SetUnitWindowSelection(s32, s32, s32, s32);
extern void Battle_DisableCursorHeightWindow(void);
extern s32 Battle_AreUnitTextPanelsInactive(void);
void Battle_SaveAndHideUnitWindows(UnitWindowTaskYieldView *taskContext, u8 *savedCursorModeOut, u8 *savedWindowActivityMaskOut, u8 *savedSelectionDescriptors, s32 *firstWindowUnitOut, s32 *secondWindowUnitOut)
{
    UiTextPanel_HideGroup(0);
    UiTextPanel_HideGroup(1);
    *savedCursorModeOut = MapCursor_GetMode();
    MapCursor_SetMode(0);
    goto c1;
b1:
    taskContext->yield(1);
c1:
    if (Battle_GetBusyUnitWindowCode() != 0) goto b1;
    *savedWindowActivityMaskOut = UiWindow_GetSharedWindowActivityMask();
    Battle_CopyUnitWindowSelectionDescriptor(savedSelectionDescriptors, 0);
    Battle_CopyUnitWindowSelectionDescriptor(savedSelectionDescriptors + 8, 1);
    *firstWindowUnitOut = Battle_GetUnitWindowSelectedUnit(0);
    *secondWindowUnitOut = Battle_GetUnitWindowSelectedUnit(1);
    Battle_SetUnitWindowSelection(0, 0, 0, 0);
    Battle_SetUnitWindowSelection(0, 0, 1, 0);
    Battle_DisableCursorHeightWindow();
    goto c2;
b2:
    taskContext->yield(1);
c2:
    if (Battle_AreUnitTextPanelsInactive() == 0) goto b2;
    goto c3;
b3:
    taskContext->yield(1);
c3:
    if (UiWindow_GetSharedWindowActivityMask() != 0) goto b3;
}
