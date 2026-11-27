#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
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
void Battle_SaveAndHideUnitWindows(Vt *vt, u8 *b, u8 *c, u8 *d, s32 *s0, s32 *s1)
{
    UiTextPanel_HideGroup(0);
    UiTextPanel_HideGroup(1);
    *b = MapCursor_GetMode();
    MapCursor_SetMode(0);
    goto c1;
b1:
    vt->f(1);
c1:
    if (Battle_GetBusyUnitWindowCode() != 0) goto b1;
    *c = UiWindow_GetSharedWindowActivityMask();
    Battle_CopyUnitWindowSelectionDescriptor(d, 0);
    Battle_CopyUnitWindowSelectionDescriptor(d + 8, 1);
    *s0 = Battle_GetUnitWindowSelectedUnit(0);
    *s1 = Battle_GetUnitWindowSelectedUnit(1);
    Battle_SetUnitWindowSelection(0, 0, 0, 0);
    Battle_SetUnitWindowSelection(0, 0, 1, 0);
    Battle_DisableCursorHeightWindow();
    goto c2;
b2:
    vt->f(1);
c2:
    if (Battle_AreUnitTextPanelsInactive() == 0) goto b2;
    goto c3;
b3:
    vt->f(1);
c3:
    if (UiWindow_GetSharedWindowActivityMask() != 0) goto b3;
}
