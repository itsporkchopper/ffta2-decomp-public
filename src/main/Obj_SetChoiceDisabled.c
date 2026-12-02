#include "obj_window.h"
extern u8 Obj_GetChoiceFlags(ObjListWindow *listWindow, s32 i);
extern void Obj_SetChoiceFlags(ObjListWindow *listWindow, s32 i, u8 choiceFlags);
void Obj_SetChoiceDisabled(ObjListWindow *listWindow, u32 choiceIndex, s32 disabled)
{
    u8 choiceFlags;
    if (listWindow->choiceCount <= choiceIndex) {
        choiceIndex = (listWindow->choiceCount - 1) & 0xff;
    }
    choiceFlags = Obj_GetChoiceFlags(listWindow, choiceIndex);
    if (disabled) choiceFlags |= 1; else choiceFlags &= ~1;
    Obj_SetChoiceFlags(listWindow, choiceIndex, choiceFlags);
}
