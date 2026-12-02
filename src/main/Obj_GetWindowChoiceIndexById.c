#include "obj_window.h"
extern ObjWindow *Obj_FindById(s32 objectId);

u32 Obj_GetWindowChoiceIndexById(s32 objectId)
{
    ObjTextWindow *object = (ObjTextWindow *)Obj_FindById(objectId);
    if (object != 0) {
        switch (object->base.kind) {
        case 0: return object->text.choices.markedChoiceIndex;
        case 1: return object->text.choices.markedChoiceIndex;
        case 2: return 0;
        }
    }
    return 0;
}
