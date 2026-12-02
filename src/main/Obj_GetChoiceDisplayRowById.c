#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);

u32 Obj_GetChoiceDisplayRowById(s32 objectId, s32 choiceIndex)
{
    ObjWindow *window = Obj_FindById(objectId);
    if (window != 0) {
        switch (window->kind) {
        case 0: return ((ObjTextWindow *)window)->text.choices.selectedChoiceIndex;
        case 1: return ((ObjTextWindow *)window)->text.choices.selectedChoiceIndex;
        case 2: {
            s32 selectedChoice = ((ObjListWindow *)window)->selectedChoice;
            s32 selectionRow = ((ObjListWindow *)window)->selectionRowWithinView;
            s32 visibleRowCount = ((ObjListWindow *)window)->visibleChoiceRowCount;
            s32 displayRow = selectionRow + (choiceIndex - selectedChoice);
            if (displayRow < 0) displayRow = 0;
            else if (displayRow >= visibleRowCount) displayRow = visibleRowCount - 1;
            return (u8)displayRow;
        }
        }
    }
    return 0;
}
