#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);

u32 Obj_GetChoiceIndexById(s32 windowId)
{
    ObjWindow *window = Obj_FindById(windowId);
    if (window != 0) {
        switch (window->kind) {
        case 0: return ((ObjTextWindow *)window)->text.choices.selectedChoiceIndex;
        case 1: return ((ObjTextWindow *)window)->text.choices.selectedChoiceIndex;
        case 2: return ((ObjListWindow *)window)->selectedChoice;
        }
    }
    return 0;
}
